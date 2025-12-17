#!/usr/bin/env node

/**
 * High-performance double buffering example
 * Demonstrates smooth animation using offscreen canvas
 */

const { RGBMatrix, RGBMatrixOptions } = require('../lib/index.js');

// Configuration for high performance
const options = new RGBMatrixOptions({
  rows: 32,
  chainLength: 1,
  parallel: 1,
  hardwareMapping: 'regular',
  pwmBits: 8, // Lower for better performance
  brightness: 80
});

try {
  const matrix = new RGBMatrix(options);
  console.log(`Matrix created: ${matrix.width}x${matrix.height}`);
  
  // Create offscreen canvas for double buffering
  let offscreenCanvas = matrix.createOffscreenCanvas();
  console.log('Double buffering enabled');
  
  let frame = 0;
  let lastTime = Date.now();
  let fps = 0;
  let fpsCounter = 0;
  let fpsTime = Date.now();
  
  // Animation loop
  function animate() {
    const startTime = process.hrtime.bigint();
    
    // Clear canvas
    offscreenCanvas.fill(0, 0, 0);
    
    // Calculate animation parameters
    const centerX = matrix.width / 2;
    const centerY = matrix.height / 2;
    const time = frame * 0.05;
    
    // Draw animated circles
    for (let i = 0; i < 3; i++) {
      const angle = time + (i * Math.PI * 2 / 3);
      const radius = 8 + Math.sin(time * 2 + i) * 3;
      const x = Math.floor(centerX + Math.cos(angle) * radius);
      const y = Math.floor(centerY + Math.sin(angle) * radius);
      
      // Draw circle
      const color = [
        [255, 0, 0], // Red
        [0, 255, 0], // Green  
        [0, 0, 255]  // Blue
      ][i];
      
      for (let dy = -3; dy <= 3; dy++) {
        for (let dx = -3; dx <= 3; dx++) {
          if (dx * dx + dy * dy <= 9) { // Circle radius 3
            const px = x + dx;
            const py = y + dy;
            if (px >= 0 && px < matrix.width && py >= 0 && py < matrix.height) {
              offscreenCanvas.setPixel(px, py, color[0], color[1], color[2]);
            }
          }
        }
      }
    }
    
    // Draw rotating square
    const squareAngle = time * 0.5;
    const squareSize = 6;
    for (let sx = -squareSize; sx <= squareSize; sx++) {
      for (let sy = -squareSize; sy <= squareSize; sy++) {
        // Rotate point
        const rx = sx * Math.cos(squareAngle) - sy * Math.sin(squareAngle);
        const ry = sx * Math.sin(squareAngle) + sy * Math.cos(squareAngle);
        
        const px = Math.floor(centerX + rx);
        const py = Math.floor(centerY + ry);
        
        if (px >= 0 && px < matrix.width && py >= 0 && py < matrix.height) {
          offscreenCanvas.setPixel(px, py, 255, 255, 0); // Yellow
        }
      }
    }
    
    // Swap on VSync for tear-free animation
    offscreenCanvas = matrix.swapOnVSync(offscreenCanvas);
    
    // Calculate performance metrics
    frame++;
    fpsCounter++;
    
    const currentTime = Date.now();
    if (currentTime - fpsTime >= 1000) {
      fps = fpsCounter;
      fpsCounter = 0;
      fpsTime = currentTime;
      
      const endTime = process.hrtime.bigint();
      const avgFrameTime = Number(endTime - startTime) / 1000000; // Convert to ms
      console.log(`FPS: ${fps}, Avg Frame Time: ${avgFrameTime.toFixed(2)}ms`);
    }
    
    // Continue animation
    setImmediate(animate);
  }
  
  console.log('Starting animation... Press Ctrl+C to exit.');
  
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