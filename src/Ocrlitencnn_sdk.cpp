#include <napi.h>
#include "OcrDetectClass.h"

Napi::Object InitAll(Napi::Env env, Napi::Object exports) {
    return NimSdk::InitImgDetect(env, exports);
}

NODE_API_MODULE(NODE_GYP_MODULE_NAME, InitAll)