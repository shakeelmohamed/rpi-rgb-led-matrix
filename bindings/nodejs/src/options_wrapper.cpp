#include <napi.h>
#include "../include/wrappers.h"
#include <cstring>
#include <vector>
#include <string>

namespace rpi_rgb_led_matrix {

// RGBMatrixOptionsWrapper Implementation
Napi::Object RGBMatrixOptionsWrapper::Init(Napi::Env env, Napi::Object exports) {
    Napi::Function func = DefineClass(env, "RGBMatrixOptions", {
        InstanceAccessor("hardwareMapping", &RGBMatrixOptionsWrapper::GetHardwareMapping, &RGBMatrixOptionsWrapper::SetHardwareMapping),
        InstanceAccessor("rows", &RGBMatrixOptionsWrapper::GetRows, &RGBMatrixOptionsWrapper::SetRows),
        InstanceAccessor("cols", &RGBMatrixOptionsWrapper::GetCols, &RGBMatrixOptionsWrapper::SetCols),
        InstanceAccessor("chainLength", &RGBMatrixOptionsWrapper::GetChainLength, &RGBMatrixOptionsWrapper::SetChainLength),
        InstanceAccessor("parallel", &RGBMatrixOptionsWrapper::GetParallel, &RGBMatrixOptionsWrapper::SetParallel),
        InstanceAccessor("pwmBits", &RGBMatrixOptionsWrapper::GetPwmBits, &RGBMatrixOptionsWrapper::SetPwmBits),
        InstanceAccessor("pwmLsbNanoseconds", &RGBMatrixOptionsWrapper::GetPwmLsbNanoseconds, &RGBMatrixOptionsWrapper::SetPwmLsbNanoseconds),
        InstanceAccessor("pwmDitherBits", &RGBMatrixOptionsWrapper::GetPwmDitherBits, &RGBMatrixOptionsWrapper::SetPwmDitherBits),
        InstanceAccessor("brightness", &RGBMatrixOptionsWrapper::GetBrightness, &RGBMatrixOptionsWrapper::SetBrightness),
        InstanceAccessor("scanMode", &RGBMatrixOptionsWrapper::GetScanMode, &RGBMatrixOptionsWrapper::SetScanMode),
        InstanceAccessor("rowAddressType", &RGBMatrixOptionsWrapper::GetRowAddressType, &RGBMatrixOptionsWrapper::SetRowAddressType),
        InstanceAccessor("multiplexing", &RGBMatrixOptionsWrapper::GetMultiplexing, &RGBMatrixOptionsWrapper::SetMultiplexing),
        InstanceAccessor("disableHardwarePulsing", &RGBMatrixOptionsWrapper::GetDisableHardwarePulsing, &RGBMatrixOptionsWrapper::SetDisableHardwarePulsing),
        InstanceAccessor("showRefreshRate", &RGBMatrixOptionsWrapper::GetShowRefreshRate, &RGBMatrixOptionsWrapper::SetShowRefreshRate),
        InstanceAccessor("inverseColors", &RGBMatrixOptionsWrapper::GetInverseColors, &RGBMatrixOptionsWrapper::SetInverseColors),
        InstanceAccessor("ledRgbSequence", &RGBMatrixOptionsWrapper::GetLedRgbSequence, &RGBMatrixOptionsWrapper::SetLedRgbSequence),
        InstanceAccessor("pixelMapperConfig", &RGBMatrixOptionsWrapper::GetPixelMapperConfig, &RGBMatrixOptionsWrapper::SetPixelMapperConfig),
        InstanceAccessor("panelType", &RGBMatrixOptionsWrapper::GetPanelType, &RGBMatrixOptionsWrapper::SetPanelType),
        InstanceAccessor("limitRefreshRateHz", &RGBMatrixOptionsWrapper::GetLimitRefreshRateHz, &RGBMatrixOptionsWrapper::SetLimitRefreshRateHz),
        InstanceAccessor("disableBusyWaiting", &RGBMatrixOptionsWrapper::GetDisableBusyWaiting, &RGBMatrixOptionsWrapper::SetDisableBusyWaiting)
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("RGBMatrixOptions", func);
    return exports;
}

RGBMatrixOptionsWrapper::RGBMatrixOptionsWrapper(const Napi::CallbackInfo& info) : Napi::ObjectWrap<RGBMatrixOptionsWrapper>(info) {
    // Initialize with zeros
    memset(&options_, 0, sizeof(options_));
}

RGBMatrixOptionsWrapper::~RGBMatrixOptionsWrapper() {
    // Clean up any allocated strings
    if (options_.hardware_mapping) {
        free(const_cast<char*>(options_.hardware_mapping));
    }
    if (options_.led_rgb_sequence) {
        free(const_cast<char*>(options_.led_rgb_sequence));
    }
    if (options_.pixel_mapper_config) {
        free(const_cast<char*>(options_.pixel_mapper_config));
    }
    if (options_.panel_type) {
        free(const_cast<char*>(options_.panel_type));
    }
}

// Property getters/setters implementation
Napi::Value RGBMatrixOptionsWrapper::GetHardwareMapping(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.hardware_mapping ? Napi::String::New(env, options_.hardware_mapping) : env.Null();
}

void RGBMatrixOptionsWrapper::SetHardwareMapping(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.hardware_mapping) {
            free(const_cast<char*>(options_.hardware_mapping));
            options_.hardware_mapping = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.hardware_mapping) {
            free(const_cast<char*>(options_.hardware_mapping));
        }
        options_.hardware_mapping = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "hardwareMapping must be a string or null").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetRows(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.rows);
}

void RGBMatrixOptionsWrapper::SetRows(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.rows = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "rows must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetCols(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.cols);
}

void RGBMatrixOptionsWrapper::SetCols(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.cols = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "cols must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetChainLength(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.chain_length);
}

void RGBMatrixOptionsWrapper::SetChainLength(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.chain_length = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "chainLength must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetParallel(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.parallel);
}

void RGBMatrixOptionsWrapper::SetParallel(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.parallel = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "parallel must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetPwmBits(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.pwm_bits);
}

void RGBMatrixOptionsWrapper::SetPwmBits(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.pwm_bits = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "pwmBits must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetPwmLsbNanoseconds(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.pwm_lsb_nanoseconds);
}

void RGBMatrixOptionsWrapper::SetPwmLsbNanoseconds(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.pwm_lsb_nanoseconds = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "pwmLsbNanoseconds must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetPwmDitherBits(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.pwm_dither_bits);
}

void RGBMatrixOptionsWrapper::SetPwmDitherBits(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.pwm_dither_bits = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "pwmDitherBits must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetBrightness(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.brightness);
}

void RGBMatrixOptionsWrapper::SetBrightness(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.brightness = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "brightness must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetScanMode(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.scan_mode);
}

void RGBMatrixOptionsWrapper::SetScanMode(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.scan_mode = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "scanMode must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetRowAddressType(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.row_address_type);
}

void RGBMatrixOptionsWrapper::SetRowAddressType(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.row_address_type = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "rowAddressType must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetMultiplexing(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.multiplexing);
}

void RGBMatrixOptionsWrapper::SetMultiplexing(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.multiplexing = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "multiplexing must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetDisableHardwarePulsing(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), options_.disable_hardware_pulsing);
}

void RGBMatrixOptionsWrapper::SetDisableHardwarePulsing(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsBoolean()) {
        options_.disable_hardware_pulsing = value.As<Napi::Boolean>().Value();
    } else {
        Napi::TypeError::New(info.Env(), "disableHardwarePulsing must be a boolean").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetShowRefreshRate(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), options_.show_refresh_rate);
}

void RGBMatrixOptionsWrapper::SetShowRefreshRate(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsBoolean()) {
        options_.show_refresh_rate = value.As<Napi::Boolean>().Value();
    } else {
        Napi::TypeError::New(info.Env(), "showRefreshRate must be a boolean").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetInverseColors(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), options_.inverse_colors);
}

void RGBMatrixOptionsWrapper::SetInverseColors(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsBoolean()) {
        options_.inverse_colors = value.As<Napi::Boolean>().Value();
    } else {
        Napi::TypeError::New(info.Env(), "inverseColors must be a boolean").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetLedRgbSequence(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.led_rgb_sequence ? Napi::String::New(env, options_.led_rgb_sequence) : env.Null();
}

void RGBMatrixOptionsWrapper::SetLedRgbSequence(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.led_rgb_sequence) {
            free(const_cast<char*>(options_.led_rgb_sequence));
            options_.led_rgb_sequence = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.led_rgb_sequence) {
            free(const_cast<char*>(options_.led_rgb_sequence));
        }
        options_.led_rgb_sequence = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "ledRgbSequence must be a string or null").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetPixelMapperConfig(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.pixel_mapper_config ? Napi::String::New(env, options_.pixel_mapper_config) : env.Null();
}

void RGBMatrixOptionsWrapper::SetPixelMapperConfig(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.pixel_mapper_config) {
            free(const_cast<char*>(options_.pixel_mapper_config));
            options_.pixel_mapper_config = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.pixel_mapper_config) {
            free(const_cast<char*>(options_.pixel_mapper_config));
        }
        options_.pixel_mapper_config = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "pixelMapperConfig must be a string or null").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetPanelType(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.panel_type ? Napi::String::New(env, options_.panel_type) : env.Null();
}

void RGBMatrixOptionsWrapper::SetPanelType(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.panel_type) {
            free(const_cast<char*>(options_.panel_type));
            options_.panel_type = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.panel_type) {
            free(const_cast<char*>(options_.panel_type));
        }
        options_.panel_type = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "panelType must be a string or null").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetLimitRefreshRateHz(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.limit_refresh_rate_hz);
}

void RGBMatrixOptionsWrapper::SetLimitRefreshRateHz(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.limit_refresh_rate_hz = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "limitRefreshRateHz must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBMatrixOptionsWrapper::GetDisableBusyWaiting(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), options_.disable_busy_waiting);
}

void RGBMatrixOptionsWrapper::SetDisableBusyWaiting(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsBoolean()) {
        options_.disable_busy_waiting = value.As<Napi::Boolean>().Value();
    } else {
        Napi::TypeError::New(info.Env(), "disableBusyWaiting must be a boolean").ThrowAsJavaScriptException();
    }
}

} // namespace rpi_rgb_led_matrix