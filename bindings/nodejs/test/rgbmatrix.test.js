const { RGBMatrix, RGBMatrixOptions, Canvas } = require('../lib/index.js');

describe('RGB Matrix Node.js Bindings', () => {
  let matrix;
  let canvas;
  
  beforeAll(() => {
    // Mock matrix for testing (won't actually initialize hardware)
    const options = new RGBMatrixOptions({
      rows: 32,
      cols: 32,
      chainLength: 1,
      parallel: 1
    });
    
    try {
      matrix = new RGBMatrix(options);
      canvas = matrix.getCanvas();
    } catch (error) {
      console.warn('Could not create matrix for testing (expected on non-Pi systems):', error.message);
    }
  });
  
  describe('RGBMatrixOptions', () => {
    test('should create with default values', () => {
      const options = new RGBMatrixOptions();
      
      expect(options.rows).toBe(32);
      expect(options.cols).toBe(32);
      expect(options.chainLength).toBe(1);
      expect(options.parallel).toBe(1);
      expect(options.brightness).toBe(100);
      expect(options.pwmBits).toBe(11);
    });
    
    test('should accept custom values', () => {
      const options = new RGBMatrixOptions({
        rows: 16,
        cols: 64,
        chainLength: 2,
        brightness: 50
      });
      
      expect(options.rows).toBe(16);
      expect(options.cols).toBe(64);
      expect(options.chainLength).toBe(2);
      expect(options.brightness).toBe(50);
    });
    
    test('should allow property modification', () => {
      const options = new RGBMatrixOptions();
      
      options.rows = 64;
      options.brightness = 80;
      options.hardwareMapping = 'adafruit-hat';
      
      expect(options.rows).toBe(64);
      expect(options.brightness).toBe(80);
      expect(options.hardwareMapping).toBe('adafruit-hat');
    });
  });
  
  describe('RGBMatrix', () => {
    test('should create matrix with options', () => {
      if (!matrix) return; // Skip if matrix couldn't be created
      
      expect(matrix).toBeInstanceOf(RGBMatrix);
      expect(typeof matrix.width).toBe('number');
      expect(typeof matrix.height).toBe('number');
    });
    
    test('should get matrix size', () => {
      if (!matrix) return;
      
      const size = matrix.getSize();
      expect(size).toHaveProperty('width');
      expect(size).toHaveProperty('height');
      expect(typeof size.width).toBe('number');
      expect(typeof size.height).toBe('number');
    });
    
    test('should control brightness', () => {
      if (!matrix) return;
      
      matrix.brightness = 50;
      expect(matrix.brightness).toBe(50);
      
      matrix.brightness = 100;
      expect(matrix.brightness).toBe(100);
    });
  });
  
  describe('Canvas', () => {
    test('should get canvas from matrix', () => {
      if (!canvas) return;
      
      expect(canvas).toBeInstanceOf(Canvas);
      expect(typeof canvas.width).toBe('number');
      expect(typeof canvas.height).toBe('number');
    });
    
    test('should get canvas size', () => {
      if (!canvas) return;
      
      const size = canvas.getSize();
      expect(size).toHaveProperty('width');
      expect(size).toHaveProperty('height');
    });
    
    test('should perform basic operations without throwing', () => {
      if (!canvas) return;
      
      expect(() => {
        canvas.clear();
        canvas.fill(255, 0, 0);
        canvas.setPixel(0, 0, 255, 255, 255);
      }).not.toThrow();
    });
  });
  
  describe('Performance', () => {
    test('should handle bulk pixel operations', () => {
      if (!canvas) return;
      
      const width = canvas.width;
      const height = canvas.height;
      const bufferSize = width * height * 3;
      const buffer = Buffer.alloc(bufferSize);
      
      // Fill buffer with test pattern
      for (let i = 0; i < bufferSize; i += 3) {
        buffer[i] = 255;     // Red
        buffer[i + 1] = 128; // Green
        buffer[i + 2] = 64;  // Blue
      }
      
      const startTime = process.hrtime.bigint();
      
      expect(() => {
        canvas.setPixelBuffer(0, 0, width, height, buffer);
      }).not.toThrow();
      
      const endTime = process.hrtime.bigint();
      const duration = Number(endTime - startTime) / 1000000; // Convert to ms
      
      // Should complete within reasonable time (adjust based on hardware)
      expect(duration).toBeLessThan(100); // 100ms max for full screen update
    });
  });
});