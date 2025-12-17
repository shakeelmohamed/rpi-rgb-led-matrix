#!/usr/bin/env node

/**
 * Pulsing brightness example - demonstrates brightness control
 * Equivalent to Python pulsing-brightness.py example
 */

const SampleBase = require('./samplebase');

class PulsingBrightness extends SampleBase {
  constructor() {
    super();
  }

  async run() {
    const maxBrightness = this.matrix.brightness;
    let count = 0;
    let c = 255;

    while (true) {
      if (this.matrix.brightness < 1) {
        this.matrix.brightness = maxBrightness;
        count += 1;
      } else {
        this.matrix.brightness -= 1;
      }

      // Cycle through colors like Python version
      const canvas = this.matrix.getCanvas();
      
      if (count % 4 === 0) {
        canvas.fill(c, 0, 0); // Red
      } else if (count % 4 === 1) {
        canvas.fill(0, c, 0); // Green
      } else if (count % 4 === 2) {
        canvas.fill(0, 0, c); // Blue
      } else if (count % 4 === 3) {
        canvas.fill(c, c, c); // White
      }

      await this.usleep(20 * 1000); // 20ms delay like Python version
    }
  }
}

// Main function
if (require.main === module) {
  const pulsingBrightness = new PulsingBrightness();
  if (!pulsingBrightness.process()) {
    pulsingBrightness.print_help();
  }
}