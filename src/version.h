#ifndef __OCR_VERSION_H__
#define __OCR_VERSION_H__

// 版本号由 binding.gyp 中的宏定义自动同步
// binding.gyp 中定义: 'OCR_SDK_VERSION="<!(node -p "require(\'./package.json\').version")"'

// 字符串化辅助宏
#define STRINGIFY(x) #x
#define TO_STRING(x) STRINGIFY(x)

#endif // __OCR_VERSION_H__