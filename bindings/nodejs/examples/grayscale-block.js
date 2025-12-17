#!/usr/bin/env node

/**
 * Grayscale block example - demonstrates grayscale patterns
 * Equivalent to Python grayscale-block.py example
 */

const SampleBase = require('./samplebase');

class GrayscaleBlock extends SampleBase {
  constructor() {
    super();
  }

  async run() {
    const canvas = this.matrix.getCanvas();
    let count = 0;
    let c = 255;

    while (true) {
      // Create grayscale gradient pattern
      for (let y = 0; y < this.matrix.height; y++) {
        for (let x = 0; x < this.matrix.width; x++) {
          // Calculate grayscale value based on position
          const grayValue = Math.floor((x / this.matrix.width) * 255);
          
          // Apply color cycling like Python version
          if (count % 4 === 0) {
            canvas.setPixel(x, y, grayValue, 0, 0); // Red gradient
          } else if (count % 4 === 1) {
            canvas.setPixel(x, y, 0, grayValue, 0); // Green gradient
          } else if (count % 4 === 2) {
            canvas.setPixel(x, y, 0, 0, grayValue); // Blue gradient
          } else if (count % 4 === 3) {
            canvas.setPixel(x, y, grayValue, grayValue, grayValue); // White gradient
          }
        }
      }

      count += 1;
      await this.usleep(100000); // 100ms delay like Python version
    }
  }
}

// Main function
if (require.main === module) {
  const grayscaleBlock = new GrayscaleBlock();
  if (!grayscaleBlock.process()) {
    grayscaleBlock.print_help();
  }
}