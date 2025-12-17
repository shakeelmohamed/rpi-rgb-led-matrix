#include <napi.h>
#include "wrappers.h"

namespace rpi_rgb_led_matrix {

// Static member definitions
Napi::FunctionReference RGBMatrixWrapper::constructor_;
Napi::FunctionReference CanvasWrapper::constructor_;
Napi::FunctionReference RGBMatrixOptionsWrapper::constructor_;
Napi::FunctionReference RGBLedRuntimeOptionsWrapper::constructor_;

// Module initialization
Napi::Object Init(Napi::Env env, Napi::Object exports) {
    // Initialize RGBMatrix class
    RGBMatrixWrapper::Init(env, exports);
    
    // Initialize Canvas class
    CanvasWrapper::Init(env, exports);
    
    // Initialize Options classes
    RGBMatrixOptionsWrapper::Init(env, exports);
    RGBLedRuntimeOptionsWrapper::Init(env, exports);

    return exports;
}

} // namespace rpi_rgb_led_matrix

// Register's module
static napi_value Init(napi_env env, napi_value exports) {
    return rpi_rgb_led_matrix::Init(Napi::Env(env), Napi::Object(env, exports)).operator napi_value();
}

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)