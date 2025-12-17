#!/usr/bin/env node

/**
 * Base class for Node.js examples, similar to Python's samplebase.py
 * Provides command line argument parsing and common matrix setup
 */

const { RGBMatrix, RGBMatrixOptions } = require('../lib/index.js');
const argparse = require('argparse');

class SampleBase {
  constructor() {
    this.parser = new argparse.ArgumentParser({
      add_help: true,
      description: 'RGB Matrix Example'
    });

    // Add standard arguments matching Python samplebase
    this.parser.add_argument('-r', '--led-rows', {
      help: 'Display rows. 16 for 16x32, 32 for 32x32. Default: 32',
      type: 'int',
      default: 32
    });

    this.parser.add_argument('--led-cols', {
      help: 'Panel columns. Typically 32 or 64. (Default: 32)',
      type: 'int', 
      default: 32
    });

    this.parser.add_argument('-c', '--led-chain', {
      help: 'Daisy-chained boards. Default: 1.',
      type: 'int',
      default: 1
    });

    this.parser.add_argument('-P', '--led-parallel', {
      help: 'For Plus-models or RPi2: parallel chains. 1..3. Default: 1',
      type: 'int',
      default: 1
    });

    this.parser.add_argument('-p', '--led-pwm-bits', {
      help: 'Bits used for PWM. Something between 1..11. Default: 11',
      type: 'int',
      default: 11
    });

    this.parser.add_argument('-b', '--led-brightness', {
      help: 'Sets brightness level. Default: 100. Range: 1..100',
      type: 'int',
      default: 100
    });

    this.parser.add_argument('-m', '--led-gpio-mapping', {
      help: 'Hardware Mapping: regular, adafruit-hat, adafruit-hat-pwm',
      choices: ['regular', 'adafruit-hat', 'adafruit-hat-pwm'],
      type: 'str'
    });

    this.parser.add_argument('--led-limit-refresh', {
      help: 'Limit refresh rate to this frequency in Hz. Useful to keep a constant refresh rate on loaded system. 0=no limit. Default: 0',
      type: 'int',
      default: 0
    });

    this.parser.add_argument('--led-scan-mode', {
      help: 'Progressive or interlaced scan. 0 Progressive, 1 Interlaced (default)',
      choices: [0, 1],
      type: 'int',
      default: 1
    });

    this.parser.add_argument('--led-pwm-dither-bits', {
      help: 'Time dithering of lower bits. Default: 0',
      type: 'int',
      default: 0
    });

    this.parser.add_argument('--led-pwm-lsb-nanoseconds', {
      help: 'Base time-unit for the on-time in the lowest significant bit in nanoseconds. Default: 130',
      type: 'int',
      default: 130
    });

    this.parser.add_argument('--led-show-refresh', {
      help: 'Shows the current refresh rate of LED panel',
      action: 'storeTrue'
    });

    this.parser.add_argument('--led-slowdown-gpio', {
      help: 'Slow down writing to GPIO. Range: 0..4. Default: 1',
      type: 'int',
      default: 1
    });

    this.parser.add_argument('--led-no-hardware-pulse', {
      help: "Don't use hardware pin-pulse generation",
      action: 'storeTrue'
    });

    this.parser.add_argument('--led-rgb-sequence', {
      help: 'Switch if your matrix has led colors swapped. Default: RGB',
      type: 'str',
      default: 'RGB'
    });

    this.parser.add_argument('--led-pixel-mapper', {
      help: 'Apply pixel mappers. e.g "Rotate:90"',
      type: 'str',
      default: ''
    });

    this.parser.add_argument('--led-row-addr-type', {
      help: '0 = default; 1=AB-addressed panels; 2=row direct; 3=ABC-addressed panels; 4 = ABC Shift + DE direct',
      choices: [0, 1, 2, 3, 4],
      type: 'int',
      default: 0
    });

    this.parser.add_argument('--led-multiplexing', {
      help: 'Multiplexing type: 0=direct; 1=strip; 2=checker; 3=spiral; 4=ZStripe; 5=ZnMirrorZStripe; 6=coreman; 7=Kaler2Scan; 8=ZStripeUneven... (Default: 0)',
      type: 'int',
      default: 0
    });

    this.parser.add_argument('--led-panel-type', {
      help: "Needed to initialize special panels. Supported: 'FM6126A'",
      type: 'str',
      default: ''
    });

    this.parser.add_argument('--led-no-drop-privs', {
      help: "Don't drop privileges from 'root' after initializing the hardware.",
      action: 'storeTrue'
    });

    this.matrix = null;
    this.args = null;
  }

  usleep(microseconds) {
    const milliseconds = microseconds / 1000;
    return new Promise(resolve => setTimeout(resolve, milliseconds));
  }

  process() {
    try {
      this.args = this.parser.parse_args();
      
      const options = new RGBMatrixOptions();

      if (this.args.led_gpio_mapping) {
        options.hardwareMapping = this.args.led_gpio_mapping;
      }
      
      options.rows = this.args.led_rows;
      options.cols = this.args.led_cols;
      options.chainLength = this.args.led_chain;
      options.parallel = this.args.led_parallel;
      options.rowAddressType = this.args.led_row_addr_type;
      options.multiplexing = this.args.led_multiplexing;
      options.pwmBits = this.args.led_pwm_bits;
      options.brightness = this.args.led_brightness;
      options.pwmLsbNanoseconds = this.args.led_pwm_lsb_nanoseconds;
      options.ledRgbSequence = this.args.led_rgb_sequence;
      options.pixelMapperConfig = this.args.led_pixel_mapper;
      options.panelType = this.args.led_panel_type;
      options.pwmDitherBits = this.args.led_pwm_dither_bits;
      options.limitRefreshRateHz = this.args.led_limit_refresh;

      if (this.args.led_show_refresh) {
        options.showRefreshRate = true;
      }

      if (this.args.led_slowdown_gpio !== null) {
        // Note: This would need to be implemented in runtime options
        // options.gpioSlowdown = this.args.led_slowdown_gpio;
      }

      if (this.args.led_no_hardware_pulse) {
        options.disableHardwarePulsing = true;
      }

      if (!this.args.led_no_drop_privs) {
        // Note: This would need to be implemented in runtime options
        // options.dropPrivileges = true;
      }

      this.matrix = new RGBMatrix(options);
      
      console.log('Press CTRL-C to stop sample');
      
      // Set up signal handling
      process.on('SIGINT', () => {
        console.log('Exiting');
        process.exit(0);
      });

      this.run();
      return true;
    } catch (error) {
      console.error('Error:', error.message);
      return false;
    }
  }

  run() {
    // Override in subclasses
    console.log('Running');
  }

  print_help() {
    this.parser.print_help();
  }
}

module.exports = SampleBase;