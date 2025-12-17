# Node.js Bindings for rpi-rgb-led-matrix

High-performance Node.js bindings for the rpi-rgb-led-matrix C++ library, providing native performance for controlling RGB LED matrices.

## Features

- **Native Performance**: Direct C++ bindings with minimal overhead
- **Cross-Platform**: Support for ARM (Raspberry Pi) and x64 (development)
- **Modern API**: Clean, idiomatic JavaScript/TypeScript interface
- **High-Performance Operations**: Bulk pixel operations for maximum throughput
- **Double Buffering**: Tear-free animations with VSync
- **TypeScript Support**: Full TypeScript definitions included
- **Memory Safe**: Proper resource management and error handling

## Installation

### Prerequisites

- Node.js 14+ 
- Raspberry Pi (for actual hardware) or any system for development
- C++ compiler and development tools

### Install from NPM

```bash
npm install rpi-rgb-led-matrix
```

### Build from Source

```bash
git clone https://github.com/hzeller/rpi-rgb-led-matrix.git
cd rpi-rgb-led-matrix/bindings/nodejs
npm install
npm run build
```

## Quick Start

```javascript
const { RGBMatrix, RGBMatrixOptions } = require('rpi-rgb-led-matrix');

// Configure matrix
const options = new RGBMatrixOptions({
  rows: 32,
  chainLength: 1,
  parallel: 1,
  hardwareMapping: 'regular' // Use 'adafruit-hat' for Adafruit HAT
});

// Create matrix
const matrix = new RGBMatrix(options);
const canvas = matrix.getCanvas();

// Draw a red pixel
canvas.setPixel(0, 0, 255, 0, 0);

// Fill with green
canvas.fill(0, 255, 0);

console.log(`Matrix size: ${matrix.width}x${matrix.height}`);
```

## API Reference

### RGBMatrixOptions

Configuration options for the LED matrix:

```javascript
const options = new RGBMatrixOptions({
  hardwareMapping: 'regular',     // 'regular', 'adafruit-hat', etc.
  rows: 32,                     // Number of rows (8, 16, 32)
  cols: 32,                     // Columns per panel (32, 64, etc.)
  chainLength: 1,               // Number of panels daisy-chained
  parallel: 1,                  // Parallel chains (1, 2, 3)
  pwmBits: 11,                  // PWM bits (1-11)
  brightness: 100,               // Brightness (1-100)
  pwmLsbNanoseconds: 130,       // PWM timing
  scanMode: 0,                  // 0=progressive, 1=interlaced
  multiplexing: 0,              // 0=direct, 1=stripe, 2=checker
  disableHardwarePulsing: false,  // Hardware pulse control
  showRefreshRate: false,        // Show refresh rate
  inverseColors: false,          // Invert RGB colors
  ledRgbSequence: 'RGB',        // LED color sequence
  pixelMapperConfig: null,       // Pixel mapper configuration
  panelType: null,              // Panel type for special panels
  limitRefreshRateHz: 0,        // Refresh rate limit
  disableBusyWaiting: false      // Disable busy waiting
});
```

### RGBMatrix

Main matrix controller:

```javascript
const matrix = new RGBMatrix(options);

// Get canvas for drawing
const canvas = matrix.getCanvas();

// Create offscreen canvas for double buffering
const offscreen = matrix.createOffscreenCanvas();

// Swap on VSync for tear-free animation
const swapped = matrix.swapOnVSync(offscreen);

// Get matrix size
const { width, height } = matrix.getSize();

// Control brightness
matrix.brightness = 80;
console.log(matrix.brightness);
```

### Canvas

Drawing surface for pixel operations:

```javascript
// Single pixel operations
canvas.setPixel(x, y, r, g, b);

// Bulk operations
canvas.setPixels(x, y, width, height, [[r,g,b], [r,g,b], ...]);

// Fill operations
canvas.fill(r, g, b);
canvas.clear();

// High-performance buffer operations
const buffer = Buffer.alloc(width * height * 3);
canvas.setPixelBuffer(0, 0, width, height, buffer);

// Get canvas size
const { width, height } = canvas.getSize();
```

## Performance Examples

### High-Performance Animation

```javascript
const { RGBMatrix, RGBMatrixOptions } = require('rpi-rgb-led-matrix');

const options = new RGBMatrixOptions({
  rows: 32,
  chainLength: 1,
  pwmBits: 8,        // Lower for better performance
  disableBusyWaiting: true
});

const matrix = new RGBMatrix(options);
const canvas = matrix.getCanvas();

// Create buffer for bulk operations
const bufferSize = matrix.width * matrix.height * 3;
const buffer = Buffer.alloc(bufferSize);

function animate() {
  // Fill buffer with pattern
  for (let i = 0; i < bufferSize; i += 3) {
    buffer[i] = Math.random() * 255;     // Red
    buffer[i + 1] = Math.random() * 255; // Green  
    buffer[i + 2] = Math.random() * 255; // Blue
  }
  
  // Bulk update - much faster than individual pixels
  canvas.setPixelBuffer(0, 0, matrix.width, matrix.height, buffer);
  
  setImmediate(animate);
}

animate();
```

### Double Buffering for Smooth Animation

```javascript
const matrix = new RGBMatrix(options);
let offscreen = matrix.createOffscreenCanvas();

function animate() {
  // Draw to offscreen buffer
  offscreen.fill(0, 0, 0);
  // ... drawing operations ...
  
  // Swap on VSync for tear-free display
  offscreen = matrix.swapOnVSync(offscreen);
  
  setImmediate(animate);
}

animate();
```

## Performance Tips

1. **Use Bulk Operations**: `setPixelBuffer()` is much faster than individual `setPixel()` calls
2. **Double Buffering**: Use `createOffscreenCanvas()` and `swapOnVSync()` for smooth animations
3. **Optimize PWM Bits**: Lower `pwmBits` for better performance at the cost of color depth
4. **Disable Busy Waiting**: Set `disableBusyWaiting: true` for maximum performance
5. **Buffer Reuse**: Reuse buffers instead of creating new ones each frame

## Hardware Support

### Raspberry Pi Models

- **Raspberry Pi 4/5**: Full support with maximum performance
- **Raspberry Pi 3**: Good performance with some limitations  
- **Raspberry Pi 2/1/Zero**: Limited performance, use lower resolutions

### Hardware Mappings

- `regular`: Standard wiring
- `adafruit-hat`: Adafruit RGB Matrix HAT
- `adafruit-hat-pwm`: Adafruit HAT with PWM modification
- `regular-pi1`: Original Raspberry Pi pinout

## Examples

See the `examples/` directory for complete examples that match the Python samples:

### Core Examples
- `simple-square.js` - Basic drawing with diagonal lines and borders (matches Python simple-square.py)
- `double-buffering.js` - Smooth animation with double buffering
- `buffer-performance.js` - High-performance bulk operations

### Text & Graphics Examples  
- `runtext.js` - Scrolling text with double buffering and blinking effects (matches Python runtext.py)
- `image-viewer.js` - Static image display with effects (matches Python image-viewer.py)

### Animation Examples
- `pulsing-brightness.js` - Brightness cycling with color changes (matches Python pulsing-brightness.py)
- `grayscale-block.js` - Grayscale gradient patterns (matches Python grayscale-block.py)
- `rotating-block-generator.js` - 3D-like rotating blocks with scanline rendering (matches Python rotating-block-generator.py)
- `race-clock.js` - Countdown timer with audio alerts (matches Python race-clock.py)

### Base Class
- `samplebase.js` - Base class with command-line argument parsing (matches Python samplebase.py)

Run examples:

```bash
npm run example:simple        # Basic square demo
npm run example:double        # Double buffering demo
npm run example:buffer         # Performance demo
npm run example:runtext       # Scrolling text
npm run example:image          # Image viewer
npm run example:pulse         # Brightness pulsing
npm run example:grayscale     # Grayscale blocks
npm run example:rotating     # Rotating blocks
npm run example:clock         # Race clock countdown
```

### Command Line Arguments

All examples support the same command-line arguments as the Python versions:

```bash
# Basic matrix configuration
node examples/simple-square.js --led-rows 32 --led-chain 2 --led-brightness 80

# Hardware mapping
node examples/simple-square.js --led-gpio-mapping adafruit-hat

# Performance options
node examples/simple-square.js --led-pwm-bits 8 --led-no-hardware-pulse

# Advanced options
node examples/simple-square.js --led-pixel-mapper "Rotate:90" --led-multiplexing 2
```

### Example Usage

```bash
# Simple 32x32 matrix
sudo node examples/simple-square.js

# 64x32 matrix with Adafruit HAT
sudo node examples/runtext.js --led-cols 64 --led-gpio-mapping adafruit-hat -t "Hello Node.js!"

# High performance mode
sudo node examples/buffer-performance.js --led-pwm-bits 8 --led-no-hardware-pulse

# Custom text with blinking
sudo node examples/runtext.js -t "Scrolling Text" -k "10,5" -C "255,255,0" -B "0,0,255"
```

## Building

### Development Build

```bash
npm run build
```

### Debug Build

```bash
npm run build:debug
```

### Clean Build

```bash
npm run clean
npm run build
```

## Cross-Platform Binary Distribution

This package uses prebuilt binaries for easy installation:

- **Linux ARM64**: Raspberry Pi 4/5
- **Linux ARMv7**: Raspberry Pi 3/Zero 2 W  
- **Linux x64**: Development and testing
- **Windows/macOS**: Development only (no GPIO access)

If prebuilt binaries are not available, the package will build from source automatically.

## Troubleshooting

### Permission Issues

GPIO access requires root privileges:

```bash
sudo node your-script.js
```

### Build Issues

Ensure build dependencies are installed:

```bash
# Ubuntu/Debian
sudo apt-get install build-essential nodejs npm

# Raspberry Pi specific
sudo apt-get install libraspberrypi-dev
```

### Performance Issues

1. Check CPU usage with `top`
2. Reduce PWM bits for better performance
3. Use bulk operations instead of individual pixels
4. Enable double buffering for animations

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests if applicable
5. Submit a pull request

## License

GPL-2.0 License - same as the original rpi-rgb-led-matrix library.

## Related Projects

- [Python Bindings](../python/) - Official Python bindings
- [C# Bindings](../c#/) - Official C# bindings
- [Original Library](../../) - C++ library and examples