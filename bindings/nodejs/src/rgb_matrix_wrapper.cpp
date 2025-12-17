#include <napi.h>
#include "../include/wrappers.h"
#include <cstring>
#include <stdexcept>

namespace rpi_rgb_led_matrix {

// RGBMatrixWrapper Implementation
Napi::Object RGBMatrixWrapper::Init(Napi::Env env, Napi::Object exports) {
    Napi::Function func = DefineClass(env, "RGBMatrix", {
        InstanceMethod("createOffscreenCanvas", &RGBMatrixWrapper::CreateOffscreenCanvas),
        InstanceMethod("getCanvas", &RGBMatrixWrapper::GetCanvas),
        InstanceMethod("swapOnVSync", &RGBMatrixWrapper::SwapOnVSync),
        InstanceMethod("getSize", &RGBMatrixWrapper::GetSize),
        InstanceAccessor("brightness", &RGBMatrixWrapper::GetBrightness, &RGBMatrixWrapper::SetBrightness),
        StaticMethod("create", &RGBMatrixWrapper::Create),
        StaticMethod("createFromOptions", &RGBMatrixWrapper::CreateFromOptions)
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("RGBMatrix", func);
    return exports;
}

RGBMatrixWrapper::RGBMatrixWrapper(const Napi::CallbackInfo& info) : Napi::ObjectWrap<RGBMatrixWrapper>(info) {
    matrix_ = nullptr;
}

RGBMatrixWrapper::~RGBMatrixWrapper() {
    if (matrix_) {
        led_matrix_delete(matrix_);
        matrix_ = nullptr;
    }
}

Napi::Value RGBMatrixWrapper::Create(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (info.Length() < 3) {
        Napi::TypeError::New(env, "Expected 3 arguments: rows, chained, parallel").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "All arguments must be numbers").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int rows = info[0].As<Napi::Number>().Int32Value();
    int chained = info[1].As<Napi::Number>().Int32Value();
    int parallel = info[2].As<Napi::Number>().Int32Value();
    
    struct RGBLedMatrix* matrix = led_matrix_create(rows, chained, parallel);
    if (!matrix) {
        Napi::Error::New(env, "Failed to create RGB matrix").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    Napi::Object obj = constructor_.New({});
    RGBMatrixWrapper* wrapper = Napi::ObjectWrap<RGBMatrixWrapper>::Unwrap(obj);
    wrapper->matrix_ = matrix;
    
    return obj;
}

Napi::Value RGBMatrixWrapper::CreateFromOptions(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (info.Length() < 1) {
        Napi::TypeError::New(env, "Expected at least 1 argument: options").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsObject()) {
        Napi::TypeError::New(env, "First argument must be an RGBMatrixOptions object").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Get the options wrapper
    Napi::Object options_obj = info[0].As<Napi::Object>();
    RGBMatrixOptionsWrapper* options_wrapper = Napi::ObjectWrap<RGBMatrixOptionsWrapper>::Unwrap(options_obj);
    
    struct RGBLedMatrix* matrix = led_matrix_create_from_options_and_rt_options(
        options_wrapper->GetOptions(), nullptr);
    
    if (!matrix) {
        Napi::Error::New(env, "Failed to create RGB matrix from options").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    Napi::Object obj = constructor_.New({});
    RGBMatrixWrapper* wrapper = Napi::ObjectWrap<RGBMatrixWrapper>::Unwrap(obj);
    wrapper->matrix_ = matrix;
    
    return obj;
}

Napi::Value RGBMatrixWrapper::CreateOffscreenCanvas(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    struct LedCanvas* canvas = led_matrix_create_offscreen_canvas(matrix_);
    if (!canvas) {
        Napi::Error::New(env, "Failed to create offscreen canvas").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Create a CanvasWrapper instance
    Napi::Function canvas_constructor = CanvasWrapper::constructor_.Value();
    Napi::Object obj = canvas_constructor.New({});
    CanvasWrapper* wrapper = Napi::ObjectWrap<CanvasWrapper>::Unwrap(obj);
    wrapper->SetCanvas(canvas, true);  // Canvas owns this
    
    return obj;
}

Napi::Value RGBMatrixWrapper::GetCanvas(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    struct LedCanvas* canvas = led_matrix_get_canvas(matrix_);
    if (!canvas) {
        Napi::Error::New(env, "Failed to get canvas").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Create a CanvasWrapper instance
    Napi::Function canvas_constructor = CanvasWrapper::constructor_.Value();
    Napi::Object obj = canvas_constructor.New({});
    CanvasWrapper* wrapper = Napi::ObjectWrap<CanvasWrapper>::Unwrap(obj);
    wrapper->SetCanvas(canvas, false);  // Canvas doesn't own this
    
    return obj;
}

Napi::Value RGBMatrixWrapper::SwapOnVSync(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (info.Length() < 1) {
        Napi::TypeError::New(env, "Expected 1 argument: canvas").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsObject()) {
        Napi::TypeError::New(env, "First argument must be a Canvas object").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Get the canvas wrapper
    Napi::Object canvas_obj = info[0].As<Napi::Object>();
    CanvasWrapper* canvas_wrapper = Napi::ObjectWrap<CanvasWrapper>::Unwrap(canvas_obj);
    
    struct LedCanvas* swapped_canvas = led_matrix_swap_on_vsync(matrix_, canvas_wrapper->GetCanvas());
    if (!swapped_canvas) {
        Napi::Error::New(env, "Failed to swap on VSync").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Update the canvas wrapper with the new canvas
    canvas_wrapper->SetCanvas(swapped_canvas, false);
    
    return canvas_obj;
}

Napi::Value RGBMatrixWrapper::GetSize(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    struct LedCanvas* canvas = led_matrix_get_canvas(matrix_);
    if (!canvas) {
        Napi::Error::New(env, "Failed to get canvas").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int width, height;
    led_canvas_get_size(canvas, &width, &height);
    
    Napi::Object result = Napi::Object::New(env);
    result.Set("width", Napi::Number::New(env, width));
    result.Set("height", Napi::Number::New(env, height));
    
    return result;
}

Napi::Value RGBMatrixWrapper::GetBrightness(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    uint8_t brightness = led_matrix_get_brightness(matrix_);
    return Napi::Number::New(env, brightness);
}

void RGBMatrixWrapper::SetBrightness(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (!matrix_) {
        Napi::Error::New(env, "RGBMatrix is not initialized").ThrowAsJavaScriptException();
        return;
    }
    
    if (!value.IsNumber()) {
        Napi::TypeError::New(env, "Brightness must be a number").ThrowAsJavaScriptException();
        return;
    }
    
    uint8_t brightness = static_cast<uint8_t>(value.As<Napi::Number>().Uint32Value());
    led_matrix_set_brightness(matrix_, brightness);
}

} // namespace rpi_rgb_led_matrix