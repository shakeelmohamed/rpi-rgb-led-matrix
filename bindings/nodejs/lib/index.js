const native = require('../build/Release/rpi_rgb_led_matrix.node');

/**
 * High-performance Node.js bindings for rpi-rgb-led-matrix
 * 
 * This module provides native performance for controlling RGB LED matrices
 * through the rpi-rgb-led-matrix C++ library.
 */

class RGBMatrixOptions {
  constructor(options = {}) {
    this._native = new native.RGBMatrixOptions();
    
    // Set default values
    this.hardwareMapping = options.hardwareMapping || null;
    this.rows = options.rows || 32;
    this.cols = options.cols || 32;
    this.chainLength = options.chainLength || 1;
    this.parallel = options.parallel || 1;
    this.pwmBits = options.pwmBits || 11;
    this.pwmLsbNanoseconds = options.pwmLsbNanoseconds || 130;
    this.pwmDitherBits = options.pwmDitherBits || 0;
    this.brightness = options.brightness || 100;
    this.scanMode = options.scanMode || 0;
    this.rowAddressType = options.rowAddressType || 0;
    this.multiplexing = options.multiplexing || 0;
    this.disableHardwarePulsing = options.disableHardwarePulsing || false;
    this.showRefreshRate = options.showRefreshRate || false;
    this.inverseColors = options.inverseColors || false;
    this.ledRgbSequence = options.ledRgbSequence || null;
    this.pixelMapperConfig = options.pixelMapperConfig || null;
    this.panelType = options.panelType || null;
    this.limitRefreshRateHz = options.limitRefreshRateHz || 0;
    this.disableBusyWaiting = options.disableBusyWaiting || false;
  }
  
  get hardwareMapping() { return this._native.hardwareMapping; }
  set hardwareMapping(value) { this._native.hardwareMapping = value; }
  
  get rows() { return this._native.rows; }
  set rows(value) { this._native.rows = value; }
  
  get cols() { return this._native.cols; }
  set cols(value) { this._native.cols = value; }
  
  get chainLength() { return this._native.chainLength; }
  set chainLength(value) { this._native.chainLength = value; }
  
  get parallel() { return this._native.parallel; }
  set parallel(value) { this._native.parallel = value; }
  
  get pwmBits() { return this._native.pwmBits; }
  set pwmBits(value) { this._native.pwmBits = value; }
  
  get pwmLsbNanoseconds() { return this._native.pwmLsbNanoseconds; }
  set pwmLsbNanoseconds(value) { this._native.pwmLsbNanoseconds = value; }
  
  get pwmDitherBits() { return this._native.pwmDitherBits; }
  set pwmDitherBits(value) { this._native.pwmDitherBits = value; }
  
  get brightness() { return this._native.brightness; }
  set brightness(value) { this._native.brightness = value; }
  
  get scanMode() { return this._native.scanMode; }
  set scanMode(value) { this._native.scanMode = value; }
  
  get rowAddressType() { return this._native.rowAddressType; }
  set rowAddressType(value) { this._native.rowAddressType = value; }
  
  get multiplexing() { return this._native.multiplexing; }
  set multiplexing(value) { this._native.multiplexing = value; }
  
  get disableHardwarePulsing() { return this._native.disableHardwarePulsing; }
  set disableHardwarePulsing(value) { this._native.disableHardwarePulsing = value; }
  
  get showRefreshRate() { return this._native.showRefreshRate; }
  set showRefreshRate(value) { this._native.showRefreshRate = value; }
  
  get inverseColors() { return this._native.inverseColors; }
  set inverseColors(value) { this._native.inverseColors = value; }
  
  get ledRgbSequence() { return this._native.ledRgbSequence; }
  set ledRgbSequence(value) { this._native.ledRgbSequence = value; }
  
  get pixelMapperConfig() { return this._native.pixelMapperConfig; }
  set pixelMapperConfig(value) { this._native.pixelMapperConfig = value; }
  
  get panelType() { return this._native.panelType; }
  set panelType(value) { this._native.panelType = value; }
  
  get limitRefreshRateHz() { return this._native.limitRefreshRateHz; }
  set limitRefreshRateHz(value) { this._native.limitRefreshRateHz = value; }
  
  get disableBusyWaiting() { return this._native.disableBusyWaiting; }
  set disableBusyWaiting(value) { this._native.disableBusyWaiting = value; }
  
  // Get the native wrapper for internal use
  getNative() {
    return this._native;
  }
}

class RGBLedRuntimeOptions {
  constructor(options = {}) {
    this._native = new native.RGBLedRuntimeOptions();
    
    // Set default values
    this.gpioSlowdown = options.gpioSlowdown || 1;
    this.daemon = options.daemon || 0;  // 0 = off, 1 = on, -1 = disabled
    this.dropPrivileges = options.dropPrivileges || 1;  // 0 = off, 1 = on, -1 = disabled
    this.doGpioInit = options.doGpioInit !== false;  // default true
    this.dropPrivUser = options.dropPrivUser || null;
    this.dropPrivGroup = options.dropPrivGroup || null;
  }
  
  get gpioSlowdown() { return this._native.gpioSlowdown; }
  set gpioSlowdown(value) { this._native.gpioSlowdown = value; }
  
  get daemon() { return this._native.daemon; }
  set daemon(value) { this._native.daemon = value; }
  
  get dropPrivileges() { return this._native.dropPrivileges; }
  set dropPrivileges(value) { this._native.dropPrivileges = value; }
  
  get doGpioInit() { return this._native.doGpioInit; }
  set doGpioInit(value) { this._native.doGpioInit = value; }
  
  get dropPrivUser() { return this._native.dropPrivUser; }
  set dropPrivUser(value) { this._native.dropPrivUser = value; }
  
  get dropPrivGroup() { return this._native.dropPrivGroup; }
  set dropPrivGroup(value) { this._native.dropPrivGroup = value; }
  
  // Get the native wrapper for internal use
  getNative() {
    return this._native;
  }
}

class Canvas {
  constructor(nativeCanvas) {
    this._native = nativeCanvas;
  }
  
  /**
   * Set a single pixel
   * @param {number} x - X coordinate
   * @param {number} y - Y coordinate  
   * @param {number} r - Red value (0-255)
   * @param {number} g - Green value (0-255)
   * @param {number} b - Blue value (0-255)
   */
  setPixel(x, y, r, g, b) {
    this._native.setPixel(x, y, r, g, b);
  }
  
  /**
   * Set multiple pixels at once
   * @param {number} x - Starting X coordinate
   * @param {number} y - Starting Y coordinate
   * @param {number} width - Width of area
   * @param {number} height - Height of area
   * @param {Array} colors - Array of [r,g,b] arrays
   */
  setPixels(x, y, width, height, colors) {
    this._native.setPixels(x, y, width, height, colors);
  }
  
  /**
   * Fill the entire canvas with a color
   * @param {number} r - Red value (0-255)
   * @param {number} g - Green value (0-255)
   * @param {number} b - Blue value (0-255)
   */
  fill(r, g, b) {
    this._native.fill(r, g, b);
  }
  
  /**
   * Clear the canvas (set all pixels to black)
   */
  clear() {
    this._native.clear();
  }
  
  /**
   * Get the canvas dimensions
   * @returns {Object} { width, height }
   */
  getSize() {
    return this._native.getSize();
  }
  
  /**
   * High-performance bulk pixel setting using Buffer
   * @param {number} x - Starting X coordinate
   * @param {number} y - Starting Y coordinate
   * @param {number} width - Width of area
   * @param {number} height - Height of area
   * @param {Buffer} buffer - RGB buffer (3 bytes per pixel)
   */
  setPixelBuffer(x, y, width, height, buffer) {
    this._native.setPixelBuffer(x, y, width, height, buffer);
  }
  
  /**
   * Get pixel data as Buffer
   * @returns {Buffer} RGB buffer (3 bytes per pixel)
   */
  getPixelBuffer() {
    return this._native.getPixelBuffer();
  }
  
  get width() {
    const size = this.getSize();
    return size.width;
  }
  
  get height() {
    const size = this.getSize();
    return size.height;
  }
  
  // Get the native wrapper for internal use
  getNative() {
    return this._native;
  }
}

class RGBMatrix {
  constructor(optionsOrRows, chained, parallel) {
    if (typeof optionsOrRows === 'number') {
      // Simple constructor: RGBMatrix(rows, chained, parallel)
      this._native = native.RGBMatrix.create(optionsOrRows, chained, parallel);
    } else {
      // Options constructor: RGBMatrix(options)
      const options = optionsOrRows || {};
      const matrixOptions = options instanceof RGBMatrixOptions ? options : new RGBMatrixOptions(options);
      this._native = native.RGBMatrix.createFromOptions(matrixOptions.getNative());
    }
  }
  
  /**
   * Create an offscreen canvas for double buffering
   * @returns {Canvas} Offscreen canvas
   */
  createOffscreenCanvas() {
    const nativeCanvas = this._native.createOffscreenCanvas();
    return new Canvas(nativeCanvas);
  }
  
  /**
   * Get the main canvas
   * @returns {Canvas} Main canvas
   */
  getCanvas() {
    const nativeCanvas = this._native.getCanvas();
    return new Canvas(nativeCanvas);
  }
  
  /**
   * Swap canvas on VSync for double buffering
   * @param {Canvas} canvas - Canvas to swap
   * @returns {Canvas} The swapped canvas
   */
  swapOnVSync(canvas) {
    const nativeCanvas = this._native.swapOnVSync(canvas.getNative());
    return new Canvas(nativeCanvas);
  }
  
  /**
   * Get matrix dimensions
   * @returns {Object} { width, height }
   */
  getSize() {
    return this._native.getSize();
  }
  
  /**
   * Get matrix brightness
   * @returns {number} Brightness (0-255)
   */
  get brightness() {
    return this._native.brightness;
  }
  
  /**
   * Set matrix brightness
   * @param {number} value - Brightness (0-255)
   */
  set brightness(value) {
    this._native.brightness = value;
  }
  
  get width() {
    const size = this.getSize();
    return size.width;
  }
  
  get height() {
    const size = this.getSize();
    return size.height;
  }
  
  // Static factory methods
  static create(rows, chained, parallel) {
    return new RGBMatrix(rows, chained, parallel);
  }
  
  static createFromOptions(options) {
    return new RGBMatrix(options);
  }
  
  // Get the native wrapper for internal use
  getNative() {
    return this._native;
  }
}

// Export classes
module.exports = {
  RGBMatrix,
  RGBMatrixOptions,
  RGBLedRuntimeOptions,
  Canvas
};