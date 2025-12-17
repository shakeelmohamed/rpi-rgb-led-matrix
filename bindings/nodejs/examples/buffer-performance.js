#!/usr/bin/env node

/**
 * High-performance buffer example
 * Demonstrates bulk pixel operations for maximum throughput
 */

const { RGBMatrix, RGBMatrixOptions } = require('../lib/index.js');

// Configuration optimized for performance
const options = new RGBMatrixOptions({
  rows: 32,
  chainLength: 1,
  parallel: 1,
  hardwareMapping: 'regular',
  pwmBits: 8, // Lower for better performance
  brightness: 100,
  disableBusyWaiting: true // Max performance
});

try {
  const matrix = new RGBMatrix(options);
  console.log(`Matrix created: ${matrix.width}x${matrix.height}`);
  
  const canvas = matrix.getCanvas();
  
  // Create RGB buffer for high-performance operations
  const bufferSize = matrix.width * matrix.height * 3; // 3 bytes per pixel (RGB)
  const buffer = Buffer.alloc(bufferSize);
  
  console.log(`Buffer size: ${bufferSize} bytes`);
  
  let frame = 0;
  let lastTime = Date.now();
  let pixelCount = 0;
  
  // High-performance animation using buffer operations
  function animate() {
    const startTime = process.hrtime.bigint();
    
    // Fill buffer with animated pattern
    const time = frame * 0.02;
    
    for (let y = 0; y < matrix.height; y++) {
      for (let x = 0; x < matrix.width; x++) {
        const bufferIndex = (y * matrix.width + x) * 3;
        
        // Create animated gradient pattern
        const r = Math.floor(128 + 127 * Math.sin(time + x * 0.1));
        const g = Math.floor(128 + 127 * Math.sin(time + y * 0.1 + Math.PI / 3));
        const b = Math.floor(128 + 127 * Math.sin(time + (x + y) * 0.05 + 2 * Math.PI / 3));
        
        buffer[bufferIndex] = r;     // Red
        buffer[bufferIndex + 1] = g; // Green
        buffer[bufferIndex + 2] = b; // Blue
        
        pixelCount++;
      }
    }
    
    // Bulk pixel update - much faster than individual setPixel calls
    canvas.setPixelBuffer(0, 0, matrix.width, matrix.height, buffer);
    
    frame++;
    
    // Performance metrics
    if (frame % 60 === 0) { // Every 60 frames
      const currentTime = Date.now();
      const elapsed = currentTime - lastTime;
      const fps = 60000 / elapsed; // 60 frames / elapsed ms * 1000
      const pixelsPerSecond = pixelCount * 1000 / elapsed;
      
      const endTime = process.hrtime.bigint();
      const frameTime = Number(endTime - startTime) / 1000000; // Convert to ms
      
      console.log(`Frame ${frame}: ${fps.toFixed(1)} FPS, ${pixelsPerSecond.toFixed(0)} pixels/sec, ${frameTime.toFixed(2)}ms/frame`);
      
      lastTime = currentTime;
      pixelCount = 0;
    }
    
    // Continue animation
    setImmediate(animate);
  }
  
  console.log('Starting high-performance buffer animation...');
  console.log('Press Ctrl+C to exit.');
  
  // Handle graceful shutdown
  process.on('SIGINT', () => {
    console.log('\nShutting down...');
    process.exit(0);
  });
  
  // Start animation
  animate();
  
} catch (error) {
  console.error('Error:', error.message);
  process.exit(1);
}