# OCR Lite NCNN SDK

[![npm version](https://img.shields.io/npm/v/ocrlitencnn_sdk.svg)](https://www.npmjs.com/package/ocrlitencnn_sdk)
[![Node.js Version](https://img.shields.io/badge/node-%3E%3D12.0.0-brightgreen.svg)](https://nodejs.org/)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

## 🚀 2025年重大升级

### 🎯 新特性亮点
- **✅ 现代Promise API**: 完全支持 async/await 和 Promise
- **✅ 跨Node版本**: 支持 Node.js 12.x - 22.x
- **✅ 中文路径完美支持**: 支持 UTF-8 中文文件路径
- **✅ 零依赖部署**: 预编译静态库，开箱即用
- **✅ 高性能**: 基于 NCNN 的轻量级 OCR 引擎
- **✅ 多平台**: Windows/macOS/Linux 完整支持

### 🔄 API 升级
- ✅ **从 Callback 升级到 Promise**: `detectImgAsync` 现在返回 Promise
- ✅ **向后兼容**: 100% 保持旧版本 API 兼容
- ✅ **错误处理**: 完善的异常捕获和错误处理

## 📦 安装

```bash
npm install ocrlitencnn_sdk
```

## 🎯 快速开始

### 现代 Promise 模式（推荐）

```javascript
const path = require('path');
const ocrlitencnn_sdk = require('ocrlitencnn_sdk');

async function recognizeText() {
    try {
        // 获取识别实例
        const ocr = ocrlitencnn_sdk.getImgDetectInstance();
        
        // 初始化模型
        const modelsPath = path.join(__dirname, 'models');
        await ocr.initModules(modelsPath);
        
        // 异步识别（推荐）
        const result = await ocr.detectImgAsync('test.png');
        console.log('识别结果:', result);
        
    } catch (error) {
        console.error('识别失败:', error);
    }
}

recognizeText();
```

### 传统同步模式

```javascript
const path = require('path');
const ocrlitencnn_sdk = require('ocrlitencnn_sdk');

// 获取识别实例
const ocr = ocrlitencnn_sdk.getImgDetectInstance();

// 初始化模型
const modelsPath = path.join(__dirname, 'models');
const success = ocr.initModules(modelsPath);

if (success) {
    // 同步识别
    const result = ocr.detectImg('test.png');
    console.log('识别结果:', result);
}
```

## 📋 API 文档

### 方法列表

| 方法 | 描述 | 参数 | 返回值 |
|------|------|------|--------|
| `getImgDetectInstance()` | 获取OCR实例 | - | OCR实例 |
| `initModules(modelsPath)` | 初始化模型 | `string` - 模型目录路径 | `boolean` - 是否成功 |
| `detectImg(imgPath)` | 同步识别图片 | `string` - 图片路径 | `string` - 识别文本 |
| `detectImgAsync(imgPath)` | **异步识别图片** | `string` - 图片路径 | `Promise<string>` - 识别文本 |

### Promise 使用示例

```javascript
// 使用 then/catch
ocr.detectImgAsync('test.png')
    .then(text => console.log('识别结果:', text))
    .catch(error => console.error('识别失败:', error));

// 使用 async/await（推荐）
async function recognize() {
    try {
        const text = await ocr.detectImgAsync('test.png');
        console.log('识别结果:', text);
    } catch (error) {
        console.error('识别失败:', error);
    }
}
```

## 🛠️ 构建指南

### 从源码构建

```bash
# 克隆仓库
git clone <repository-url>
cd fs-base-elec-ocrlitencnn

# 安装依赖
npm install

# 构建项目
npm run rebuild

# 运行测试
npm test
```

### 验证构建

```bash
# 验证API兼容性
node -e "
const ocrlitencnn_sdk = require('./build/Release/ocrlitencnn_sdk.node');
console.log('✅ 模块加载成功');
console.log('✅ getImgDetectInstance:', typeof ocrlitencnn_sdk.getImgDetectInstance);
const instance = ocrlitencnn_sdk.getImgDetectInstance();
console.log('✅ initModules:', typeof instance.initModules);
console.log('✅ detectImg:', typeof instance.detectImg);
console.log('✅ detectImgAsync:', typeof instance.detectImgAsync);
"
```

## ?? 项目结构

```
fs-base-elec-ocrlitencnn/
├── src/
│   ├── Ocrlitencnn_sdk.cpp          # 主入口文件
│   ├── ocr/
│   │   ├── OcrDetectClass.cpp       # 主要实现
│   │   ├── OcrDetectClass.h         # 头文件
│   │   └── OcrDetectEventHandler.*  # 事件处理
├── libs/                            # 预编译库
│   ├── ncnn-static/
│   ├── ocr-static/
│   └── opencv-static/
├── models/                          # 模型文件
│   ├── dbnet_op                     # 检测模型
│   ├── angle_op                     # 角度模型
│   ├── crnn_lite_op                 # 识别模型
│   └── keys.txt                     # 字符映射
├── test/                            # 测试文件
│   ├── node/
│   │   └── index.js                 # 测试脚本
│   └── test_promise.js              # Promise测试
├── README.md                        # 本文档
└── binding.gyp                      # 构建配置
```

## 📋 测试

### 运行测试

```bash
# 运行基础测试
npm test

# 运行Promise测试
node test_promise.js
```

### 测试用例

```javascript
// 测试中文路径
const ocr = ocrlitencnn_sdk.getImgDetectInstance();
const result = await ocr.detectImgAsync('测试/中文路径/测试图片.png');

// 测试错误处理
try {
    await ocr.detectImgAsync('不存在的文件.png');
} catch (error) {
    console.log('错误捕获成功:', error.message);
}
```

## 🐛 常见问题

### Q: 支持哪些 Node.js 版本？
A: 支持 Node.js 12.x - 22.x 所有版本

### Q: 是否支持中文路径？
A: ✅ 完全支持 UTF-8 中文路径

### Q: 如何更新模型？
A: 将新模型文件放入 `models/` 目录，保持原文件名即可

### Q: 构建失败怎么办？
A: 检查 Node.js 版本 >= 12.0.0，并确保已安装 node-gyp

### Q: 如何获取迁移详情？
A: 项目已包含完整的迁移文档，支持 100% API 向后兼容

## 📄 许可证

MIT License

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📞 技术支持

- **GitHub Issues**: 提交问题反馈
- **文档**: 项目包含完整的技术文档
- **示例**: 提供丰富的使用示例