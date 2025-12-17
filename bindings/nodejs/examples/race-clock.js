#!/usr/bin/env node

/**
 * Race clock example - displays countdown timer with audio alerts
 * Equivalent to Python race-clock.py example
 */

const SampleBase = require('./samplebase');

class RaceClock extends SampleBase {
  constructor() {
    super();
    
    // Override default options for race clock
    this.parser.add_argument('--led-cols', {
      type: 'int',
      default: 64,
      help: 'Panel columns. Typically 32 or 64. (Default: 64)'
    });
    
    this.parser.add_argument('--led-no-drop-privs', {
      action: 'storeTrue',
      help: "Don't drop privileges from 'root' after initializing the hardware.",
      default: false
    });
  }

  async run() {
    // Audio configuration (placeholder - would need actual audio file)
    const redAlertSound = null; // Replace with actual WAV file path
    
    // Utility functions
    const clearScreen = () => {
      const canvas = this.matrix.getCanvas();
      canvas.clear();
    };

    const playAudio = (filePath) => {
      // Play audio file using system command (placeholder)
      if (filePath) {
        console.log(`Would play audio: ${filePath}`);
        // In real implementation: require('child_process').spawn('aplay', [filePath]);
      }
    };

    const displayClock = () => {
      clearScreen();
      
      // Simple text rendering (would use font in real implementation)
      const timeStr = this.clockwork;
      const countdownStr = `:${this.countdown}`;
      
      // Draw time (simplified - would use graphics library)
      this.drawText(timeStr, 3, 10, [255, 0, 0]); // Red
      this.drawText(countdownStr, 15, 26, [255, 255, 255]); // White
    };

    this.drawText = (text, x, y, color) => {
      // Simplified text drawing - would use proper font rendering
      const canvas = this.matrix.getCanvas();
      for (let i = 0; i < text.length; i++) {
        const char = text[i];
        // Draw character as simple blocks (placeholder)
        for (let dy = 0; dy < 8; dy++) {
          for (let dx = 0; dx < 6; dx++) {
            const px = x + i * 7 + dx;
            const py = y + dy;
            if (px >= 0 && px < this.matrix.width && py >= 0 && py < this.matrix.height) {
              canvas.setPixel(px, py, color[0], color[1], color[2]);
            }
          }
        }
      }
    };

    // Main loop variables
    const countdownLength = 10; // Set the countdown length
    let soundPlayed = false; // Audio flag for 4-second countdown

    while (true) {
      const startTime = new Date();
      this.clockwork = startTime.toTimeString().substring(0, 8); // HH:MM:SS format

      // Countdown calculation
      const currentSecond = startTime.getSeconds();
      this.countdown = Math.abs((currentSecond % countdownLength) - countdownLength);

      // Display the clock and countdown
      displayClock();

      // Countdown logic
      if (this.countdown > 5) {
        soundPlayed = false; // Reset flag when not in the red zone
      } else if (this.countdown <= 5) {
        if (this.countdown === 4 && !soundPlayed) {
          playAudio(redAlertSound); // Play audio when countdown is 4
          soundPlayed = true;
        }
      }

      if (this.countdown === 1) {
        await this.sleep(1000); // Wait 1 second
        clearScreen();
        this.drawText('START', 12, 21, [0, 255, 0]); // Green
        await this.sleep(1000);
      }

      // Calculate time spent in this loop iteration
      const elapsed = (new Date() - startTime);
      
      // Adjust sleep to ensure each loop runs precisely for 1 second
      const sleepTime = Math.max(0, 1000 - elapsed);
      await this.sleep(sleepTime);
    }
  }

  sleep(ms) {
    return new Promise(resolve => setTimeout(resolve, ms));
  }
}

// Main function
if (require.main === module) {
  const raceClock = new RaceClock();
  if (!raceClock.process()) {
    raceClock.print_help();
  }
}