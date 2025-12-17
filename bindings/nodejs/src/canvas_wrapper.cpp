#include <napi.h>
#include "../include/wrappers.h"
#include <cstring>
#include <vector>

namespace rpi_rgb_led_matrix {

// CanvasWrapper Implementation
Napi::Object CanvasWrapper::Init(Napi::Env env, Napi::Object exports) {
    Napi::Function func = DefineClass(env, "Canvas", {
        InstanceMethod("setPixel", &CanvasWrapper::SetPixel),
        InstanceMethod("setPixels", &CanvasWrapper::SetPixels),
        InstanceMethod("fill", &CanvasWrapper::Fill),
        InstanceMethod("clear", &CanvasWrapper::Clear),
        InstanceMethod("getSize", &CanvasWrapper::GetSize),
        InstanceMethod("setPixelBuffer", &CanvasWrapper::SetPixelBuffer),
        InstanceMethod("getPixelBuffer", &CanvasWrapper::GetPixelBuffer)
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("Canvas", func);
    return exports;
}

CanvasWrapper::CanvasWrapper(const Napi::CallbackInfo& info) : Napi::ObjectWrap<CanvasWrapper>(info) {
    canvas_ = nullptr;
    owns_canvas_ = false;
}

CanvasWrapper::~CanvasWrapper() {
    // Note: We don't delete the canvas here as it's managed by the RGBMatrix
    canvas_ = nullptr;
}

Napi::Value CanvasWrapper::SetPixel(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (info.Length() < 5) {
        Napi::TypeError::New(env, "Expected 5 arguments: x, y, r, g, b").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsNumber() || 
        !info[3].IsNumber() || !info[4].IsNumber()) {
        Napi::TypeError::New(env, "All arguments must be numbers").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int x = info[0].As<Napi::Number>().Int32Value();
    int y = info[1].As<Napi::Number>().Int32Value();
    uint8_t r = static_cast<uint8_t>(info[2].As<Napi::Number>().Uint32Value());
    uint8_t g = static_cast<uint8_t>(info[3].As<Napi::Number>().Uint32Value());
    uint8_t b = static_cast<uint8_t>(info[4].As<Napi::Number>().Uint32Value());
    
    led_canvas_set_pixel(canvas_, x, y, r, g, b);
    
    return env.Undefined();
}

Napi::Value CanvasWrapper::SetPixels(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (info.Length() < 4) {
        Napi::TypeError::New(env, "Expected 4 arguments: x, y, width, height, colors").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsNumber() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "First 4 arguments must be numbers").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int x = info[0].As<Napi::Number>().Int32Value();
    int y = info[1].As<Napi::Number>().Int32Value();
    int width = info[2].As<Napi::Number>().Int32Value();
    int height = info[3].As<Napi::Number>().Int32Value();
    
    if (info.Length() < 5 || !info[4].IsArray()) {
        Napi::TypeError::New(env, "Fifth argument must be an array of colors").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    Napi::Array colors_array = info[4].As<Napi::Array>();
    uint32_t num_colors = colors_array.Length();
    
    if (num_colors != static_cast<uint32_t>(width * height)) {
        Napi::TypeError::New(env, "Color array length must equal width * height").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    // Convert JavaScript color array to C array
    std::vector<struct Color> colors(num_colors);
    for (uint32_t i = 0; i < num_colors; i++) {
        Napi::Value color_val = colors_array[i];
        if (color_val.IsArray()) {
            Napi::Array color_array = color_val.As<Napi::Array>();
            if (color_array.Length() >= 3) {
                Napi::Value r_val = color_array[0u];
                Napi::Value g_val = color_array[1u];
                Napi::Value b_val = color_array[2u];
                colors[i].r = static_cast<uint8_t>(r_val.As<Napi::Number>().Uint32Value());
                colors[i].g = static_cast<uint8_t>(g_val.As<Napi::Number>().Uint32Value());
                colors[i].b = static_cast<uint8_t>(b_val.As<Napi::Number>().Uint32Value());
            }
        }
    }
    
    led_canvas_set_pixels(canvas_, x, y, width, height, colors.data());
    
    return env.Undefined();
}

Napi::Value CanvasWrapper::Fill(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (info.Length() < 3) {
        Napi::TypeError::New(env, "Expected 3 arguments: r, g, b").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "All arguments must be numbers").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    uint8_t r = static_cast<uint8_t>(info[0].As<Napi::Number>().Uint32Value());
    uint8_t g = static_cast<uint8_t>(info[1].As<Napi::Number>().Uint32Value());
    uint8_t b = static_cast<uint8_t>(info[2].As<Napi::Number>().Uint32Value());
    
    led_canvas_fill(canvas_, r, g, b);
    
    return env.Undefined();
}

Napi::Value CanvasWrapper::Clear(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    led_canvas_clear(canvas_);
    
    return env.Undefined();
}

Napi::Value CanvasWrapper::GetSize(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int width, height;
    led_canvas_get_size(canvas_, &width, &height);
    
    Napi::Object result = Napi::Object::New(env);
    result.Set("width", Napi::Number::New(env, width));
    result.Set("height", Napi::Number::New(env, height));
    
    return result;
}

Napi::Value CanvasWrapper::SetPixelBuffer(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (info.Length() < 5) {
        Napi::TypeError::New(env, "Expected 5 arguments: x, y, width, height, buffer").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    if (!info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsNumber() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "First 4 arguments must be numbers").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int x = info[0].As<Napi::Number>().Int32Value();
    int y = info[1].As<Napi::Number>().Int32Value();
    int width = info[2].As<Napi::Number>().Int32Value();
    int height = info[3].As<Napi::Number>().Int32Value();
    
    if (!info[4].IsBuffer()) {
        Napi::TypeError::New(env, "Fifth argument must be a Buffer").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    Napi::Buffer<uint8_t> buffer = info[4].As<Napi::Buffer<uint8_t>>();
    
    if (buffer.Length() < static_cast<size_t>(width * height * 3)) {
        Napi::TypeError::New(env, "Buffer is too small for the specified dimensions").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    uint8_t* data = buffer.Data();
    
    // High-performance bulk pixel setting
    for (int py = 0; py < height; py++) {
        for (int px = 0; px < width; px++) {
            int buffer_index = (py * width + px) * 3;
            uint8_t r = data[buffer_index];
            uint8_t g = data[buffer_index + 1];
            uint8_t b = data[buffer_index + 2];
            led_canvas_set_pixel(canvas_, x + px, y + py, r, g, b);
        }
    }
    
    return env.Undefined();
}

Napi::Value CanvasWrapper::GetPixelBuffer(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    
    if (!canvas_) {
        Napi::Error::New(env, "Canvas is not initialized").ThrowAsJavaScriptException();
        return env.Null();
    }
    
    int width, height;
    led_canvas_get_size(canvas_, &width, &height);
    
    // Create buffer for RGB data
    size_t buffer_size = width * height * 3;
    Napi::Buffer<uint8_t> buffer = Napi::Buffer<uint8_t>::New(env, buffer_size);
    uint8_t* data = buffer.Data();
    
    // Note: This is a simplified implementation
    // In a real implementation, you'd need to read pixel data from the canvas
    // Since the C API doesn't provide a direct way to read pixels back,
    // this would need to be implemented at the C++ level or stored in a shadow buffer
    
    // For now, fill with black
    memset(data, 0, buffer_size);
    
    return buffer;
}

} // namespace rpi_rgb_led_matrix