/**
 * OCR Lite NCNN SDK - TypeScript 类型定义
 * @version 2.0.0
 */
declare module 'ocrlitencnn_sdk' {
    /**
     * OCR识别实例
     */
    export interface OcrInstance {
        /**
         * 初始化OCR模型
         * @param modelsPath 模型文件目录路径
         * @returns 是否初始化成功
         */
        initModules(modelsPath: string): boolean;
        
        /**
         * 同步识别图片文字
         * @param imgPath 图片文件路径
         * @returns 识别的文本内容
         */
        detectImg(imgPath: string): string;
        
        /**
         * 异步识别图片文字（Callback版本）
         * @param imgPath 图片文件路径
         * @param callback 回调函数，接收识别文本
         */
        detectImgAsync(imgPath: string, callback: (text: string) => void): void;
    }
    
    /**
     * 获取OCR识别实例
     * @returns OCR识别实例
     */
    export function getImgDetectInstance(): OcrInstance;
    
    /**
     * 获取OCR识别实例（别名）
     * @returns OCR识别实例
     */
    export function getOcrInstance(): OcrInstance;
    
    /**
     * 获取OCR SDK版本号
     * @returns SDK版本号字符串
     */
    export function version(): string;
    
    // 默认导出
    const ocrlitencnn_sdk: {
        getImgDetectInstance: typeof getImgDetectInstance;
        version: typeof version;
    };
    
    export default ocrlitencnn_sdk;
}