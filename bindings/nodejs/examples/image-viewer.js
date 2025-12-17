#!/usr/bin/env node

/**
 * Image viewer example - displays static images
 * Equivalent to Python image-viewer.py example
 */

const { RGBMatrix, RGBMatrixOptions } = require('../lib/index.js');
const fs = require('fs');
const path = require('path');

// Simple image processing for common formats
class SimpleImageProcessor {
  static loadImage(imageFile) {
    try {
      // For now, we'll create a simple colored pattern
      // In a real implementation, you'd use a library like 'sharp' or 'jimp'
      console.log(`Loading image: ${imageFile}`);
      console.log('Note: This is a simplified implementation. For full image support, install an image processing library.');
      
      // Create a simple gradient pattern as placeholder
      return {
        width: 32,
        height: 32,
        data: this.createGradientPattern(32, 32)
      };
    } catch (error) {
      throw new Error(`Failed to load image: ${error.message}`);
    }
  }
  
  static createGradientPattern(width, height) {
    const data = [];
    for (let y = 0; y < height; y++) {
      for (let x = 0; x < width; x++) {
        // Create a nice gradient pattern
        const r = Math.floor((x / width) * 255);
        const g = Math.floor((y / height) * 255);
        const b = Math.floor(((x + y) / (width + height)) * 255);
        data.push([r, g, b]);
      }
    }
    return data;
  }
  
  static thumbnail(image, maxWidth, maxHeight) {
    // Simple nearest-neighbor scaling
    const scale = Math.min(maxWidth / image.width, maxHeight / image.height);
    if (scale >= 1) return image;
    
    const newWidth = Math.floor(image.width * scale);
    const newHeight = Math.floor(image.height * scale);
    const data = [];
    
    for (let y = 0; y < newHeight; y++) {
      for (let x = 0; x < newWidth; x++) {
        const srcX = Math.floor(x / scale);
        const srcY = Math.floor(y / scale);
        const srcIndex = srcY * image.width + srcX;
        data.push(image.data[srcIndex]);
      }
    }
    
    return {
      width: newWidth,
      height: newHeight,
      data: data
    };
  }
}

if (process.argv.length < 3) {
  console.error('Require an image argument');
  console.error('Usage: node image-viewer.js <image-file>');
  process.exit(1);
}

const imageFile = process.argv[2];

try {
  // Load and process image
  let image = SimpleImageProcessor.loadImage(imageFile);
  
  // Configuration for the matrix
  const options = new RGBMatrixOptions({
    rows: 32,
    chainLength: 1,
    parallel: 1,
    hardwareMapping: 'regular'  // Use 'adafruit-hat' for Adafruit HAT
  });
  
  const matrix = new RGBMatrix(options);
  console.log(`Matrix created: ${matrix.width}x${matrix.height}`);
  
  // Make image fit our screen
  image = SimpleImageProcessor.thumbnail(image, matrix.width, matrix.height);
  
  // Get canvas for drawing
  const canvas = matrix.getCanvas();
  
  // Convert image data to buffer and display
  const buffer = Buffer.alloc(image.width * image.height * 3);
  let bufferIndex = 0;
  
  for (let y = 0; y < image.height; y++) {
    for (let x = 0; x < image.width; x++) {
      const pixelIndex = y * image.width + x;
      const [r, g, b] = image.data[pixelIndex];
      
      buffer[bufferIndex++] = r;
      buffer[bufferIndex++] = g;
      buffer[bufferIndex++] = b;
    }
  }
  
  // Display the image using high-performance buffer operation
  canvas.setPixelBuffer(0, 0, image.width, image.height, buffer);
  
  console.log('Image displayed. Press CTRL-C to stop.');
  
  // Keep the program running
  process.on('SIGINT', () => {
    console.log('\nExiting');
    process.exit(0);
  });
  
  // Simple animation - cycle through different effects
  let effect = 0;
  const effects = ['normal', 'invert', 'grayscale'];
  
  setInterval(() => {
    effect = (effect + 1) % effects.length;
    console.log(`Applying effect: ${effects[effect]}`);
    
    let bufferIndex = 0;
    for (let y = 0; y < image.height; y++) {
      for (let x = 0; x < image.width; x++) {
        const pixelIndex = y * image.width + x;
        let [r, g, b] = image.data[pixelIndex];
        
        switch (effects[effect]) {
          case 'invert':
            r = 255 - r;
            g = 255 - g;
            b = 255 - b;
            break;
          case 'grayscale':
            const gray = Math.floor(0.299 * r + 0.587 * g + 0.114 * b);
            r = g = b = gray;
            break;
        }
        
        buffer[bufferIndex++] = r;
        buffer[bufferIndex++] = g;
        buffer[bufferIndex++] = b;
      }
    }
    
    canvas.setPixelBuffer(0, 0, image.width, image.height, buffer);
  }, 3000); // Change effect every 3 seconds
  
} catch (error) {
  console.error('Error:', error.message);
  process.exit(1);
}