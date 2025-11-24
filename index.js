/**
 * OCR Lite NCNN SDK - 高性能OCR识别库
 * 支持Node.js 12.x-22.x，提供Promise异步API
 * 
 * @version 2.0.0
 * @author zengjing
 * @license MIT
 */

/**
 * 懒加载的OCR模块
 */
let ocrlitencnn_sdk = null;

/**
 * 获取OCR模块实例
 * @returns {Object} OCR模块
 */
function getOcrModule() {
    if (!ocrlitencnn_sdk) {
        try {
            // 优先尝试加载Release版本
            ocrlitencnn_sdk = require('./build/Release/ocrlitencnn_sdk.node');
        } catch (error) {
            try {
                // 尝试加载Debug版本
                ocrlitencnn_sdk = require('./build/Debug/ocrlitencnn_sdk.node');
            } catch (debugError) {
                // 抛出更有帮助的错误信息
                const errorMessage = `
无法加载 OCR Lite NCNN SDK 模块，可能原因：
1. 模块未构建：请运行 'npm run rebuild'
2. Node.js版本不兼容：需要 >= 12.0.0
3. 平台不支持：当前仅支持 Windows/macOS/Linux x64
4. 依赖缺失：请确保已安装 node-gyp

原始错误: ${error.message}
`;
                throw new Error(errorMessage);
            }
        }
    }
    return ocrlitencnn_sdk;
}

/**
 * OCR识别实例包装器
 */
class OcrProxy {
    constructor() {
        this._instance = null;
    }

    /**
     * 获取真实实例
     * @returns {Object} OCR实例
     */
    _getInstance() {
        if (!this._instance) {
            const module = getOcrModule();
            this._instance = module.getImgDetectInstance();
        }
        return this._instance;
    }

    /**
     * 初始化OCR模型（懒加载）
     * @param {string} modelsPath 模型文件目录路径
     * @returns {boolean} 是否初始化成功
     */
    initModules(modelsPath) {
        return this._getInstance().initModules(modelsPath);
    }

    /**
     * 同步识别图片文字（懒加载）
     * @param {string} imgPath 图片文件路径
     * @returns {string} 识别的文本内容
     */
    detectImg(imgPath) {
        return this._getInstance().detectImg(imgPath);
    }

    /**
     * 异步识别图片文字（懒加载）
     * @param {string} imgPath 图片文件路径
     * @param {function} callback 回调函数，接收识别文本
     */
    detectImgAsync(imgPath, callback) {
        return this._getInstance().detectImgAsync(imgPath, callback);
    }
}

/**
 * 创建OCR识别实例（懒加载）
 * @returns {OcrProxy} OCR识别实例代理
 */
function createOcrInstance() {
    return new OcrProxy();
}

// 单例模式
let _ocrInstance = null;

/**
 * 获取OCR识别实例（懒加载）
 * @returns {OcrProxy} OCR识别实例
 */
function getOcrInstance() {
    if (!_ocrInstance) {
        _ocrInstance = createOcrInstance();
    }
    return _ocrInstance;
}

/**
 * 获取OCR识别实例（别名，兼容旧版）
 * @returns {OcrProxy} OCR识别实例
 */
function getImgDetectInstance() {
    return getOcrInstance();
}

// 导出
module.exports = {
    getImgDetectInstance,
    getOcrInstance,
    createOcrInstance,
    default: {
        getImgDetectInstance,
        getOcrInstance
    }
};

// 为了方便使用，也可以直接导出代理实例
// 这样用户可以直接使用：require('ocrlitencnn_sdk').detectImgAsync('image.png')
module.exports.initModules = function(modelsPath) {
    return getOcrInstance().initModules(modelsPath);
};

module.exports.detectImg = function(imgPath) {
    return getOcrInstance().detectImg(imgPath);
};

module.exports.detectImgAsync = function(imgPath, callback) {
    return getOcrInstance().detectImgAsync(imgPath, callback);
};