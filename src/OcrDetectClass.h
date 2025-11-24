#ifndef OCR_SDK_CLASS_H
#define OCR_SDK_CLASS_H

#include <napi.h>
#include "OcrLite.h"
#include "sdk_define.h"

NAMESPACE_NIMSDK_BEGIN

// 初始化图片识别接口
Napi::Object InitImgDetect(Napi::Env env, Napi::Object exports);

class CImgDetect : public Napi::ObjectWrap<CImgDetect>
{
public:
    static Napi::Function Init(Napi::Env env);
    static Napi::Value GetInstance(const Napi::CallbackInfo& info);

    CImgDetect(const Napi::CallbackInfo& info);
    ~CImgDetect();

private:
    static Napi::FunctionReference constructor;
    static OcrLite ocrLite;

    // 实例方法
    Napi::Value InitModules(const Napi::CallbackInfo& info);
    Napi::Value DetectImg(const Napi::CallbackInfo& info);
    Napi::Value DetectImgAsync(const Napi::CallbackInfo& info);
};

NAMESPACE_NIMSDK_END

#endif // OCR_SDK_CLASS_H