#include "pch.h"
#include "OcrDetectClass.h"
#include "sdk_util.h"
#include "util/func_callback_args_util.h"
#include "util/base_file_util.h"
#include "util/string_util.h"
#include "version.h"
#include <iostream>
#include <fstream>

using namespace std;

NAMESPACE_NIMSDK_BEGIN

Napi::FunctionReference CImgDetect::constructor;
OcrLite CImgDetect::ocrLite;

Napi::Object InitImgDetect(Napi::Env env, Napi::Object exports) {
    exports.Set("ImgDetect", CImgDetect::Init(env));
    exports.Set("getImgDetectInstance", Napi::Function::New(env, CImgDetect::GetInstance));
    exports.Set("version", Napi::Function::New(env, [](const Napi::CallbackInfo& info) -> Napi::Value {
        Napi::Env env = info.Env();
        return Napi::String::New(env, OCR_SDK_VERSION);
    }));
    return exports;
}

Napi::Function CImgDetect::Init(Napi::Env env) {
    Napi::Function func = DefineClass(env, "ImgDetect", {
        InstanceMethod("initModules", &CImgDetect::InitModules),
        InstanceMethod("detectImg", &CImgDetect::DetectImg),
        InstanceMethod("detectImgAsync", &CImgDetect::DetectImgAsync)
    });
    
    constructor = Napi::Persistent(func);
    constructor.SuppressDestruct();
    
    return func;
}

Napi::Value CImgDetect::GetInstance(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    Napi::FunctionReference* constructor = &CImgDetect::constructor;
    return constructor->New({});
}

CImgDetect::CImgDetect(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<CImgDetect>(info) {
    Napi::Env env = info.Env();
    
    if (!info.IsConstructCall()) {
        Napi::TypeError::New(env, "Must use 'new' operator").ThrowAsJavaScriptException();
        return;
    }
}

CImgDetect::~CImgDetect() {

}

Napi::Value CImgDetect::InitModules(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    // 方法入口日志
    std::cout << "[InitModules] 参数信息: " << info.Length() << "个参数" << std::endl;
    
    try {
        if (info.Length() < 1 || !info[0].IsString()) {
            Napi::TypeError::New(env, "Expected 1 string parameter for modules path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        std::string modules_path = info[0].As<Napi::String>().Utf8Value();
        
        // 路径验证
        if (modules_path.empty()) {
            Napi::Error::New(env, "Empty modules path provided").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查路径是否为有效的UTF-8
        try {
            std::string test = modules_path;
        } catch (const std::exception& e) {
            Napi::Error::New(env, "Invalid UTF-8 encoding in path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查路径是否存在
#if defined(OS_WIN)
        if (!nbase::FilePathIsExist(StringToWString(modules_path), false)) {
#else
        if (!nbase::FilePathIsExist(modules_path, false)) {
#endif
            Napi::Error::New(env, "Modules path does not exist: " + modules_path).ThrowAsJavaScriptException();
            return env.Null();
        }
        
        if (modules_path.back() != '/') {
            modules_path.push_back('/');
        }
        
        std::string modelDetPath = modules_path + "dbnet_op";
        std::string modelClsPath = modules_path + "angle_op";
        std::string modelRecPath = modules_path + "crnn_lite_op";
        std::string keysPath = modules_path + "keys.txt";
        
        int numThread = 8;
        int flagGpu = -1;
        
        ocrLite.setNumThread(numThread);
        ocrLite.initLogger(true, false, false);
        ocrLite.Logger("[init models] the ocr sdk detect modules path: %s\n", modules_path.c_str());
        ocrLite.setGpuIndex(flagGpu);
        
        bool initModelsRet = ocrLite.initModels(modelDetPath, modelClsPath, modelRecPath, keysPath);
        
        if (!initModelsRet) {
            Napi::Error::New(env, "Failed to initialize OCR models").ThrowAsJavaScriptException();
            return Napi::Boolean::New(env, false);
        }
        
        return Napi::Boolean::New(env, true);
        
    } catch (const std::exception& e) {
        Napi::Error::New(env, std::string("Exception in InitModules: ") + e.what()).ThrowAsJavaScriptException();
        return env.Null();
    }
}

Napi::Value CImgDetect::DetectImg(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    // 方法入口日志
    std::cout << "[DetectImg] 参数信息: " << info.Length() << "个参数" << std::endl;
    
    try {
        if (info.Length() < 1 || !info[0].IsString()) {
            Napi::TypeError::New(env, "Expected 1 string parameter for image path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        std::string img_path = info[0].As<Napi::String>().Utf8Value();
        
        // 路径验证
        if (img_path.empty()) {
            Napi::Error::New(env, "Empty image path provided").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查路径是否为有效的UTF-8
        try {
            std::string test = img_path;
        } catch (const std::exception& e) {
            Napi::Error::New(env, "Invalid UTF-8 encoding in image path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查文件是否存在
#if defined(OS_WIN)
        if (!nbase::FilePathIsExist(StringToWString(img_path), false)) {
#else
        if (!nbase::FilePathIsExist(img_path, false)) {
#endif
            Napi::Error::New(env, "Image file does not exist: " + img_path).ThrowAsJavaScriptException();
            return env.Null();
        }
        
        std::string imgDir, imgName;
        PathString wcsImgPath, wcsImgDir, wcsImgName;
        
#if defined(OS_WIN)
        wcsImgPath = CSdkUtil::String2Wstring(CSdkUtil::UTF8ToString(img_path));
#else
        wcsImgPath = img_path;
#endif
        
        nbase::FilePathApartDirectory(wcsImgPath, wcsImgDir);
        nbase::FilePathApartFileName(wcsImgPath, wcsImgName);
        
#if defined(OS_WIN)
        imgDir = CSdkUtil::Wstring2String(wcsImgDir);
        imgName = CSdkUtil::Wstring2String(wcsImgName);
        if (imgDir.back() != '\\' && imgDir.back() != '/') {
            imgDir.push_back('\\');
        }
#else
        imgDir = wcsImgDir;
        imgName = wcsImgName;
        if (imgDir.back() != '/') {
            imgDir.push_back('/');
        }
#endif
        
        ocrLite.Logger("[detect img] imgDir:%s imgName:%s", imgDir.c_str(), imgName.c_str());
        
        int padding = 50;
        int maxSideLen = 1024;
        float boxScoreThresh = 0.6f;
        float boxThresh = 0.3f;
        float unClipRatio = 2.0f;
        bool doAngle = true;
        bool mostAngle = true;
        
        OcrResult result = ocrLite.detect(imgDir.c_str(), imgName.c_str(), padding, maxSideLen, 
                                         boxScoreThresh, boxThresh, unClipRatio, doAngle, mostAngle);
        
        // 打印 OCR 详细结果
        std::cout << "=== OCR 详细结果 ===" << std::endl;
        std::cout << "DBNet 推理时间: " << result.dbNetTime << "s" << std::endl;
        std::cout << "总检测时间: " << result.detectTime << "s" << std::endl;
        std::cout << "合并文本: " << result.strRes << std::endl;
        std::cout << "文本块数量: " << result.textBlocks.size() << std::endl;
        
        for (size_t i = 0; i < result.textBlocks.size(); i++) {
            const TextBlock& block = result.textBlocks[i];
            std::cout << "\n文本块 " << i+1 << ":" << std::endl;
            std::cout << "  文本内容: " << block.text << std::endl;
            std::cout << "  置信度: " << block.boxScore << std::endl;
            std::cout << "  角度类别: " << block.angleIndex << std::endl;
            std::cout << "  角度置信度: " << block.angleScore << std::endl;
            std::cout << "  角度识别时间: " << block.angleTime << "s" << std::endl;
            
            std::cout << "  文本框坐标: ";
            for (const auto& point : block.boxPoint) {
                std::cout << "(" << point.x << "," << point.y << ") ";
            }
            std::cout << std::endl;
            
            std::cout << "  字符置信度: ";
            for (float score : block.charScores) {
                std::cout << score << " ";
            }
            std::cout << std::endl;
        }
        
        return Napi::String::New(env, result.strRes);
        
    } catch (const std::exception& e) {
        Napi::Error::New(env, std::string("Exception in DetectImg: ") + e.what()).ThrowAsJavaScriptException();
        return env.Null();
    }
}

Napi::Value CImgDetect::DetectImgAsync(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    // 方法入口日志
    std::cout << "[DetectImgAsync] 参数信息: " << info.Length() << "个参数" << std::endl;
    
    try {
        if (info.Length() < 2) {
            Napi::TypeError::New(env, "Expected at least 2 parameter: image path & callback").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        if (!info[0].IsString()) {
            Napi::TypeError::New(env, "Expected string parameter for image path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        std::string img_path = info[0].As<Napi::String>().Utf8Value();
        Napi::Function callback1;
        if (info.Length() >= 2 && info[1].IsFunction()) {
            callback1 = info[1].As<Napi::Function>();
        } else {
            callback1 = Napi::Function();   // empty callback
        }
        
        // 路径验证
        if (img_path.empty()) {
            Napi::Error::New(env, "Empty image path provided").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查路径是否为有效的UTF-8
        try {
            std::string test = img_path;
        } catch (const std::exception& e) {
            Napi::Error::New(env, "Invalid UTF-8 encoding in image path").ThrowAsJavaScriptException();
            return env.Null();
        }
        
        // 检查文件是否存在
#if defined(OS_WIN)
        if (!nbase::FilePathIsExist(StringToWString(img_path), false)) {
#else
        if (!nbase::FilePathIsExist(img_path, false)) {
#endif
            Napi::Error::New(env, "Image file does not exist: " + img_path).ThrowAsJavaScriptException();
            return env.Null();
        }
        
        std::string imgDir, imgName;
        PathString wcsImgPath, wcsImgDir, wcsImgName;
        
#if defined(OS_WIN)
        wcsImgPath = CSdkUtil::String2Wstring(CSdkUtil::UTF8ToString(img_path));
#else
        wcsImgPath = img_path;
#endif
        
        nbase::FilePathApartDirectory(wcsImgPath, wcsImgDir);
        nbase::FilePathApartFileName(wcsImgPath, wcsImgName);
        
#if defined(OS_WIN)
        imgDir = CSdkUtil::Wstring2String(wcsImgDir);
        imgName = CSdkUtil::Wstring2String(wcsImgName);
        if (imgDir.back() != '\\' && imgDir.back() != '/') {
            imgDir.push_back('\\');
        }
#else
        imgDir = wcsImgDir;
        imgName = wcsImgName;
        if (imgDir.back() != '/') {
            imgDir.push_back('/');
        }
#endif
        
        // 创建Callback异步工作器
        class CallbackAsyncWorker : public Napi::AsyncWorker {
        public:
            CallbackAsyncWorker(Napi::Function& callback, OcrLite& ocr,
                               const std::string& imgDir, const std::string& imgName)
                : Napi::AsyncWorker(callback), imgDir_(imgDir), imgName_(imgName), ocrLite_(ocr) {}
            
            ~CallbackAsyncWorker() {
                // 清理资源
                result_.clear();
                result_.shrink_to_fit();
            }
            
        protected:
            void Execute() override {
                try {
                    int padding = 50;
                    int maxSideLen = 1024;
                    float boxScoreThresh = 0.6f;
                    float boxThresh = 0.3f;
                    float unClipRatio = 2.0f;
                    bool doAngle = true;
                    bool mostAngle = true;
                    
                    std::cout << "[CallbackAsyncWorker] 开始异步检测" << std::endl;
                    OcrResult result = ocrLite_.detect(imgDir_.c_str(), imgName_.c_str(), 
                                                     padding, maxSideLen, boxScoreThresh, 
                                                     boxThresh, unClipRatio, doAngle, mostAngle);
                    
                    std::cout << "[CallbackAsyncWorker] 检测完成，结果长度: " << result.strRes.length() << std::endl;
                    
                    // 释放OpenCV图像内存
                    if (!result.boxImg.empty()) {
                        result.boxImg.release();
                    }
                    
                    // 清理文本块中的大对象
                    for (auto& block : result.textBlocks) {
                        block.boxPoint.clear();
                        block.boxPoint.shrink_to_fit();
                        block.charScores.clear();
                        block.charScores.shrink_to_fit();
                    }
                    result.textBlocks.clear();
                    result.textBlocks.shrink_to_fit();
                    
                    result_ = std::move(result.strRes);
                    
                } catch (const std::exception& e) {
                    SetError(e.what());
                }
            }
            
            void OnOK() override {
                Napi::HandleScope scope(Env());
                std::cout << "[CallbackAsyncWorker] OnOK " << Callback().IsEmpty() << Napi::Function().IsEmpty() << std::endl;
                Callback().Call({Napi::String::New(Env(), result_), Env().Null()});
            }
            
            void OnError(const Napi::Error& e) override {
                Napi::HandleScope scope(Env());
                std::cout << "[CallbackAsyncWorker] OnError" << std::endl;
                Callback().Call({Env().Undefined(), e.Value()});
            }
        private:
            std::string imgDir_;
            std::string imgName_;
            OcrLite& ocrLite_;
            std::string result_;
        };
        
        auto* worker = new CallbackAsyncWorker(callback1, ocrLite, imgDir, imgName);
        worker->Queue();
        
        return env.Undefined();
        
    } catch (const std::exception& e) {
        Napi::Error::New(env, std::string("Exception in DetectImgAsync: ") + e.what()).ThrowAsJavaScriptException();
        return env.Null();
    }
}


NAMESPACE_NIMSDK_END
