#pragma once

#include <cstdint>
#include <napi.h>
#include "../../../include/led-matrix-c.h"

namespace rpi_rgb_led_matrix {

// Forward declarations
class RGBMatrixWrapper;
class CanvasWrapper;



// RGBMatrix wrapper class
class RGBMatrixWrapper : public Napi::ObjectWrap<RGBMatrixWrapper> {
public:
    static Napi::Object Init(Napi::Env env, Napi::Object exports);
    RGBMatrixWrapper(const Napi::CallbackInfo& info);
    ~RGBMatrixWrapper();

    // Matrix operations
    Napi::Value CreateOffscreenCanvas(const Napi::CallbackInfo& info);
    Napi::Value GetCanvas(const Napi::CallbackInfo& info);
    Napi::Value SwapOnVSync(const Napi::CallbackInfo& info);
    Napi::Value GetSize(const Napi::CallbackInfo& info);
    
    // Properties
    Napi::Value GetBrightness(const Napi::CallbackInfo& info);
    void SetBrightness(const Napi::CallbackInfo& info, const Napi::Value& value);
    
    // Static factory methods
    static Napi::Value Create(const Napi::CallbackInfo& info);
    static Napi::Value CreateFromOptions(const Napi::CallbackInfo& info);

private:
    struct RGBLedMatrix* matrix_;
    static Napi::FunctionReference constructor_;
};

// Canvas wrapper class
class CanvasWrapper : public Napi::ObjectWrap<CanvasWrapper> {
public:
    static Napi::Object Init(Napi::Env env, Napi::Object exports);
    CanvasWrapper(const Napi::CallbackInfo& info);
    ~CanvasWrapper();

    // Canvas operations
    Napi::Value SetPixel(const Napi::CallbackInfo& info);
    Napi::Value SetPixels(const Napi::CallbackInfo& info);
    Napi::Value Fill(const Napi::CallbackInfo& info);
    Napi::Value Clear(const Napi::CallbackInfo& info);
    Napi::Value GetSize(const Napi::CallbackInfo& info);
    
    // High-performance bulk operations
    Napi::Value SetPixelBuffer(const Napi::CallbackInfo& info);
    Napi::Value GetPixelBuffer(const Napi::CallbackInfo& info);

public:
    // Helper methods for other wrapper classes
    void SetCanvas(struct LedCanvas* canvas, bool owns) {
        canvas_ = canvas;
        owns_canvas_ = owns;
    }
    
    struct LedCanvas* GetCanvas() {
        return canvas_;
    }

    static Napi::FunctionReference constructor_;

private:
    struct LedCanvas* canvas_;
    bool owns_canvas_;  // Whether we should delete the canvas
};

// Options wrapper classes
class RGBMatrixOptionsWrapper : public Napi::ObjectWrap<RGBMatrixOptionsWrapper> {
public:
    static Napi::Object Init(Napi::Env env, Napi::Object exports);
    RGBMatrixOptionsWrapper(const Napi::CallbackInfo& info);
    ~RGBMatrixOptionsWrapper();

    // Property getters/setters
    Napi::Value GetHardwareMapping(const Napi::CallbackInfo& info);
    void SetHardwareMapping(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetRows(const Napi::CallbackInfo& info);
    void SetRows(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetCols(const Napi::CallbackInfo& info);
    void SetCols(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetChainLength(const Napi::CallbackInfo& info);
    void SetChainLength(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetParallel(const Napi::CallbackInfo& info);
    void SetParallel(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetPwmBits(const Napi::CallbackInfo& info);
    void SetPwmBits(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetPwmLsbNanoseconds(const Napi::CallbackInfo& info);
    void SetPwmLsbNanoseconds(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetPwmDitherBits(const Napi::CallbackInfo& info);
    void SetPwmDitherBits(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetBrightness(const Napi::CallbackInfo& info);
    void SetBrightness(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetScanMode(const Napi::CallbackInfo& info);
    void SetScanMode(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetRowAddressType(const Napi::CallbackInfo& info);
    void SetRowAddressType(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetMultiplexing(const Napi::CallbackInfo& info);
    void SetMultiplexing(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDisableHardwarePulsing(const Napi::CallbackInfo& info);
    void SetDisableHardwarePulsing(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetShowRefreshRate(const Napi::CallbackInfo& info);
    void SetShowRefreshRate(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetInverseColors(const Napi::CallbackInfo& info);
    void SetInverseColors(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetLedRgbSequence(const Napi::CallbackInfo& info);
    void SetLedRgbSequence(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetPixelMapperConfig(const Napi::CallbackInfo& info);
    void SetPixelMapperConfig(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetPanelType(const Napi::CallbackInfo& info);
    void SetPanelType(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetLimitRefreshRateHz(const Napi::CallbackInfo& info);
    void SetLimitRefreshRateHz(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDisableBusyWaiting(const Napi::CallbackInfo& info);
    void SetDisableBusyWaiting(const Napi::CallbackInfo& info, const Napi::Value& value);

    // Get underlying C struct
    struct RGBLedMatrixOptions* GetOptions() { return &options_; }

private:
    struct RGBLedMatrixOptions options_;
    static Napi::FunctionReference constructor_;
};

class RGBLedRuntimeOptionsWrapper : public Napi::ObjectWrap<RGBLedRuntimeOptionsWrapper> {
public:
    static Napi::Object Init(Napi::Env env, Napi::Object exports);
    RGBLedRuntimeOptionsWrapper(const Napi::CallbackInfo& info);
    ~RGBLedRuntimeOptionsWrapper();

    // Property getters/setters
    Napi::Value GetGpioSlowdown(const Napi::CallbackInfo& info);
    void SetGpioSlowdown(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDaemon(const Napi::CallbackInfo& info);
    void SetDaemon(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDropPrivileges(const Napi::CallbackInfo& info);
    void SetDropPrivileges(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDoGpioInit(const Napi::CallbackInfo& info);
    void SetDoGpioInit(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDropPrivUser(const Napi::CallbackInfo& info);
    void SetDropPrivUser(const Napi::CallbackInfo& info, const Napi::Value& value);
    Napi::Value GetDropPrivGroup(const Napi::CallbackInfo& info);
    void SetDropPrivGroup(const Napi::CallbackInfo& info, const Napi::Value& value);

    // Get underlying C struct
    struct RGBLedRuntimeOptions* GetOptions() { return &options_; }

private:
    struct RGBLedRuntimeOptions options_;
    static Napi::FunctionReference constructor_;
};

} // namespace rpi_rgb_led_matrix