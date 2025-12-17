#include <napi.h>
#include "../include/wrappers.h"
#include <cstring>
#include <string>

namespace rpi_rgb_led_matrix {

// RGBLedRuntimeOptionsWrapper Implementation
Napi::Object RGBLedRuntimeOptionsWrapper::Init(Napi::Env env, Napi::Object exports) {
    Napi::Function func = DefineClass(env, "RGBLedRuntimeOptions", {
        InstanceAccessor("gpioSlowdown", &RGBLedRuntimeOptionsWrapper::GetGpioSlowdown, &RGBLedRuntimeOptionsWrapper::SetGpioSlowdown),
        InstanceAccessor("daemon", &RGBLedRuntimeOptionsWrapper::GetDaemon, &RGBLedRuntimeOptionsWrapper::SetDaemon),
        InstanceAccessor("dropPrivileges", &RGBLedRuntimeOptionsWrapper::GetDropPrivileges, &RGBLedRuntimeOptionsWrapper::SetDropPrivileges),
        InstanceAccessor("doGpioInit", &RGBLedRuntimeOptionsWrapper::GetDoGpioInit, &RGBLedRuntimeOptionsWrapper::SetDoGpioInit),
        InstanceAccessor("dropPrivUser", &RGBLedRuntimeOptionsWrapper::GetDropPrivUser, &RGBLedRuntimeOptionsWrapper::SetDropPrivUser),
        InstanceAccessor("dropPrivGroup", &RGBLedRuntimeOptionsWrapper::GetDropPrivGroup, &RGBLedRuntimeOptionsWrapper::SetDropPrivGroup)
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("RGBLedRuntimeOptions", func);
    return exports;
}

RGBLedRuntimeOptionsWrapper::RGBLedRuntimeOptionsWrapper(const Napi::CallbackInfo& info) : Napi::ObjectWrap<RGBLedRuntimeOptionsWrapper>(info) {
    // Initialize with zeros
    memset(&options_, 0, sizeof(options_));
}

RGBLedRuntimeOptionsWrapper::~RGBLedRuntimeOptionsWrapper() {
    // Clean up any allocated strings
    if (options_.drop_priv_user) {
        free(const_cast<char*>(options_.drop_priv_user));
    }
    if (options_.drop_priv_group) {
        free(const_cast<char*>(options_.drop_priv_group));
    }
}

// Property getters/setters implementation
Napi::Value RGBLedRuntimeOptionsWrapper::GetGpioSlowdown(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.gpio_slowdown);
}

void RGBLedRuntimeOptionsWrapper::SetGpioSlowdown(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.gpio_slowdown = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "gpioSlowdown must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBLedRuntimeOptionsWrapper::GetDaemon(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.daemon);
}

void RGBLedRuntimeOptionsWrapper::SetDaemon(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.daemon = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "daemon must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBLedRuntimeOptionsWrapper::GetDropPrivileges(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), options_.drop_privileges);
}

void RGBLedRuntimeOptionsWrapper::SetDropPrivileges(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsNumber()) {
        options_.drop_privileges = value.As<Napi::Number>().Int32Value();
    } else {
        Napi::TypeError::New(info.Env(), "dropPrivileges must be a number").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBLedRuntimeOptionsWrapper::GetDoGpioInit(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), options_.do_gpio_init);
}

void RGBLedRuntimeOptionsWrapper::SetDoGpioInit(const Napi::CallbackInfo& info, const Napi::Value& value) {
    if (value.IsBoolean()) {
        options_.do_gpio_init = value.As<Napi::Boolean>().Value();
    } else {
        Napi::TypeError::New(info.Env(), "doGpioInit must be a boolean").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBLedRuntimeOptionsWrapper::GetDropPrivUser(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.drop_priv_user ? Napi::String::New(env, options_.drop_priv_user) : env.Null();
}

void RGBLedRuntimeOptionsWrapper::SetDropPrivUser(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.drop_priv_user) {
            free(const_cast<char*>(options_.drop_priv_user));
            options_.drop_priv_user = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.drop_priv_user) {
            free(const_cast<char*>(options_.drop_priv_user));
        }
        options_.drop_priv_user = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "dropPrivUser must be a string or null").ThrowAsJavaScriptException();
    }
}

Napi::Value RGBLedRuntimeOptionsWrapper::GetDropPrivGroup(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    return options_.drop_priv_group ? Napi::String::New(env, options_.drop_priv_group) : env.Null();
}

void RGBLedRuntimeOptionsWrapper::SetDropPrivGroup(const Napi::CallbackInfo& info, const Napi::Value& value) {
    Napi::Env env = info.Env();
    
    if (value.IsNull() || value.IsUndefined()) {
        if (options_.drop_priv_group) {
            free(const_cast<char*>(options_.drop_priv_group));
            options_.drop_priv_group = nullptr;
        }
    } else if (value.IsString()) {
        std::string str = value.As<Napi::String>().Utf8Value();
        if (options_.drop_priv_group) {
            free(const_cast<char*>(options_.drop_priv_group));
        }
        options_.drop_priv_group = strdup(str.c_str());
    } else {
        Napi::TypeError::New(env, "dropPrivGroup must be a string or null").ThrowAsJavaScriptException();
    }
}

} // namespace rpi_rgb_led_matrix