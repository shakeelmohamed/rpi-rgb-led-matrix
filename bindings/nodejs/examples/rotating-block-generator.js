#!/usr/bin/env node

/**
 * Rotating block generator example - demonstrates 3D-like rotation
 * Equivalent to Python rotating-block-generator.py example
 */

const SampleBase = require('./samplebase');

class RotatingBlockGenerator extends SampleBase {
  constructor() {
    super();
  }

  async run() {
    let offscreenCanvas = this.matrix.createOffscreenCanvas();
    let angle = 0;
    let frame = 0;

    while (true) {
      // Clear canvas
      offscreenCanvas.fill(0, 0, 0);

      // Calculate rotation parameters
      const centerX = this.matrix.width / 2;
      const centerY = this.matrix.height / 2;
      const blockSize = 8;
      const distance = 10;

      // Create rotating blocks
      for (let i = 0; i < 4; i++) {
        const blockAngle = angle + (i * Math.PI / 2);
        const x = Math.floor(centerX + Math.cos(blockAngle) * distance);
        const y = Math.floor(centerY + Math.sin(blockAngle) * distance);

        // Draw block with rotation effect
        this.drawRotatedBlock(offscreenCanvas, x, y, blockSize, blockAngle, i);
      }

      // Add some visual effects
      this.drawCenterPattern(offscreenCanvas, centerX, centerY, frame);

      // Swap on VSync for tear-free animation
      offscreenCanvas = this.matrix.swapOnVSync(offscreenCanvas);

      // Update animation parameters
      angle += 0.05; // Rotation speed
      frame++;

      await this.usleep(20000); // 20ms delay like Python version
    }
  }

  drawRotatedBlock(canvas, centerX, centerY, size, angle, blockIndex) {
    const colors = [
      [255, 0, 0],   // Red
      [0, 255, 0],   // Green
      [0, 0, 255],   // Blue
      [255, 255, 0]  // Yellow
    ];

    const [r, g, b] = colors[blockIndex % colors.length];

    // Calculate rotated corners
    const corners = [];
    for (let i = 0; i < 4; i++) {
      const cornerAngle = angle + (i * Math.PI / 2);
      const dx = Math.cos(cornerAngle) * size / 2;
      const dy = Math.sin(cornerAngle) * size / 2;
      corners.push({
        x: Math.floor(centerX + dx),
        y: Math.floor(centerY + dy)
      });
    }

    // Draw filled block using scanline algorithm
    this.drawFilledPolygon(canvas, corners, r, g, b);
  }

  drawFilledPolygon(canvas, corners, r, g, b) {
    if (corners.length < 3) return;

    // Find bounding box
    let minX = Math.max(0, ...corners.map(c => c.x));
    let maxX = Math.min(canvas.width - 1, ...corners.map(c => c.x));
    let minY = Math.max(0, ...corners.map(c => c.y));
    let maxY = Math.min(canvas.height - 1, ...corners.map(c => c.y));

    // Simple scanline fill
    for (let y = minY; y <= maxY; y++) {
      const intersections = [];

      // Find intersections with this scanline
      for (let i = 0; i < corners.length; i++) {
        const p1 = corners[i];
        const p2 = corners[(i + 1) % corners.length];

        if ((p1.y <= y && p2.y > y) || (p2.y <= y && p1.y > y)) {
          const x = p1.x + (y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
          intersections.push(x);
        }
      }

      // Sort intersections and fill between pairs
      if (intersections.length >= 2) {
        intersections.sort((a, b) => a - b);
        for (let i = 0; i < intersections.length; i += 2) {
          const startX = Math.max(minX, Math.floor(intersections[i]));
          const endX = Math.min(maxX, Math.floor(intersections[i + 1] || intersections[i]));
          
          for (let x = startX; x <= endX; x++) {
            canvas.setPixel(x, y, r, g, b);
          }
        }
      }
    }
  }

  drawCenterPattern(canvas, centerX, centerY, frame) {
    // Draw animated center pattern
    const time = frame * 0.1;
    const radius = 3;

    for (let angle = 0; angle < Math.PI * 2; angle += Math.PI / 6) {
      const x = Math.floor(centerX + Math.cos(angle + time) * radius);
      const y = Math.floor(centerY + Math.sin(angle + time) * radius);

      if (x >= 0 && x < canvas.width && y >= 0 && y < canvas.height) {
        const brightness = Math.floor(128 + 127 * Math.sin(time * 2 + angle));
        canvas.setPixel(x, y, brightness, brightness, brightness);
      }
    }
  }
}

// Main function
if (require.main === module) {
  const rotatingBlockGenerator = new RotatingBlockGenerator();
  if (!rotatingBlockGenerator.process()) {
    rotatingBlockGenerator.print_help();
  }
}