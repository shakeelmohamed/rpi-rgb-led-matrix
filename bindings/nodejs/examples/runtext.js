#!/usr/bin/env node

/**
 * Display scrolling text with double-buffering
 * Equivalent to Python runtext.py example
 */

const SampleBase = require('./samplebase');
const { Canvas } = require('../lib/index.js');

const DEFAULT_FONT = "../../../fonts/7x13.bdf";

function color(value) {
  try {
    const parts = value.split(',').map(v => parseInt(v.trim()));
    if (parts.length !== 3 || parts.some(v => isNaN(v) || v < 0 || v > 255)) {
      throw new Error(`${value} is an invalid color value. Expected R,G,B values between 0-255, ex: 255,255,255`);
    }
    return parts;
  } catch (error) {
    throw new Error(`${value} is an invalid color value. Expected R,G,B values between 0-255, ex: 255,255,255`);
  }
}

class RunText extends SampleBase {
  constructor() {
    super();
    
    this.parser.add_argument('-f', '--font', {
      help: 'Path to *.bdf-font to be used',
      default: DEFAULT_FONT
    });
    
    this.parser.add_argument('-t', '--text', {
      help: 'The text to scroll on the RGB LED panel',
      default: 'Hello world!'
    });
    
    this.parser.add_argument('-y', {
      type: 'int',
      help: 'Shift Y-Origin of displaying text (Default: 10)',
      default: 10
    });
    
    this.parser.add_argument('-l', '--loop', {
      type: 'int',
      help: 'Number of loops through the text'
    });
    
    this.parser.add_argument('-k', '--blink', {
      help: 'Blink while scrolling. Keep on and off for these amount of scrolled pixels. Ex: 10,5',
      default: null
    });
    
    this.parser.add_argument('-C', '--text-color', {
      type: color,
      help: 'Text color. Default 255,255,255 (white)',
      default: '255,255,255'
    });
    
    this.parser.add_argument('-B', '--background-color', {
      type: color,
      help: 'Background color. Default 0,0,0 (black)',
      default: '0,0,0'
    });
  }

  async run() {
    const bgColor = this.args.background_color;
    
    // Create canvases for double buffering
    const mainCanvas = this.matrix.createOffscreenCanvas();
    const bgCanvas = this.matrix.createOffscreenCanvas();
    bgCanvas.fill(bgColor[0], bgColor[1], bgColor[2]);
    
    // Note: Font loading would need to be implemented
    // For now, we'll simulate text drawing with simple pixels
    let x_pos = mainCanvas.width;
    
    // Looping params
    let i = 0;
    const loop_max = this.args.loop || Number.POSITIVE_INFINITY;
    
    // Blinking params
    let blink_on_for, blink_off_for;
    if (this.args.blink) {
      [blink_on_for, blink_off_for] = this.args.blink.split(',').map(v => parseInt(v.trim()));
    } else {
      blink_on_for = Number.POSITIVE_INFINITY;
      blink_off_for = 0;
    }
    
    let blink_ct = 0;
    let blink_on = true;
    
    while (i < loop_max) {
      x_pos -= 1;
      
      if (blink_on) {
        if (blink_ct >= blink_on_for) {
          blink_on = false;
          blink_ct = 0;
        }
        
        // Clear to background color
        mainCanvas.fill(bgColor[0], bgColor[1], bgColor[2]);
        
        // Simulate text drawing (would use font in real implementation)
        const text = this.args.text;
        const textWidth = Math.min(text.length * 6, mainCanvas.width); // Approximate text width
        
        if (x_pos + textWidth >= 0) {
          // Draw text as simple colored blocks
          for (let j = 0; j < text.length; j++) {
            const charX = x_pos + j * 6;
            if (charX >= 0 && charX < mainCanvas.width) {
              // Draw character as a simple block
              for (let dy = 0; dy < 8; dy++) {
                for (let dx = 0; dx < 5; dx++) {
                  if (charX + dx >= 0 && charX + dx < mainCanvas.width &&
                      this.args.y + dy >= 0 && this.args.y + dy < mainCanvas.height) {
                    mainCanvas.setPixel(charX + dx, this.args.y + dy, 
                      this.args.text_color[0], this.args.text_color[1], this.args.text_color[2]);
                  }
                }
              }
            }
          }
        }
        
        mainCanvas = this.matrix.swapOnVSync(mainCanvas);
        
        if (x_pos + textWidth < 0) {
          i += 1;
          x_pos = mainCanvas.width;
        }
      } else {
        if (blink_ct >= blink_off_for) {
          blink_on = true;
          blink_ct = 0;
        }
        this.matrix.swapOnVSync(bgCanvas);
      }
      
      blink_ct += 1;
      
      // Sleep for 50ms like Python version
      await this.usleep(50000);
    }
  }
}

// Main function
if (require.main === module) {
  const runText = new RunText();
  if (!runText.process()) {
    runText.print_help();
  }
}