#!/usr/bin/env node

/**
 * Simple square example - demonstrates basic matrix operations
 * Equivalent to Python simple-square.py example
 */

const SampleBase = require('./samplebase');

class SimpleSquare extends SampleBase {
  constructor() {
    super();
  }

  async run() {
    // Create offscreen canvas for double buffering (like Python version)
    let offscreenCanvas = this.matrix.createOffscreenCanvas();
    
    while (true) {
      // Draw diagonal white line from top-left to bottom-right
      for (let x = 0; x < this.matrix.width; x++) {
        offscreenCanvas.setPixel(x, x, 255, 255, 255);
      }
      
      // Draw diagonal magenta line from top-right to bottom-left  
      for (let x = 0; x < this.matrix.width; x++) {
        offscreenCanvas.setPixel(x, offscreenCanvas.height - 1 - x, 255, 0, 255);
      }
      
      // Draw top and bottom edges in red
      for (let x = 0; x < offscreenCanvas.width; x++) {
        offscreenCanvas.setPixel(x, 0, 255, 0, 0);
        offscreenCanvas.setPixel(x, offscreenCanvas.height - 1, 255, 255, 0);
      }
      
      // Draw left and right edges in cyan
      for (let y = 0; y < offscreenCanvas.height; y++) {
        offscreenCanvas.setPixel(0, y, 0, 255, 255);
        offscreenCanvas.setPixel(offscreenCanvas.width - 1, y, 0, 255, 0);
      }
      
      // Swap on VSync for tear-free display
      offscreenCanvas = this.matrix.swapOnVSync(offscreenCanvas);
      
      // Small delay to control animation speed
      await this.usleep(20000); // 20ms delay like Python version
    }
  }
}

// Main function
if (require.main === module) {
  const simpleSquare = new SimpleSquare();
  if (!simpleSquare.process()) {
    simpleSquare.print_help();
  }
}