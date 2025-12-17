export declare class RGBMatrixOptions {
  constructor(options?: {
    hardwareMapping?: string | null;
    rows?: number;
    cols?: number;
    chainLength?: number;
    parallel?: number;
    pwmBits?: number;
    pwmLsbNanoseconds?: number;
    pwmDitherBits?: number;
    brightness?: number;
    scanMode?: number;
    rowAddressType?: number;
    multiplexing?: number;
    disableHardwarePulsing?: boolean;
    showRefreshRate?: boolean;
    inverseColors?: boolean;
    ledRgbSequence?: string | null;
    pixelMapperConfig?: string | null;
    panelType?: string | null;
    limitRefreshRateHz?: number;
    disableBusyWaiting?: boolean;
  });
  
  hardwareMapping: string | null;
  rows: number;
  cols: number;
  chainLength: number;
  parallel: number;
  pwmBits: number;
  pwmLsbNanoseconds: number;
  pwmDitherBits: number;
  brightness: number;
  scanMode: number;
  rowAddressType: number;
  multiplexing: number;
  disableHardwarePulsing: boolean;
  showRefreshRate: boolean;
  inverseColors: boolean;
  ledRgbSequence: string | null;
  pixelMapperConfig: string | null;
  panelType: string | null;
  limitRefreshRateHz: number;
  disableBusyWaiting: boolean;
}

export declare class RGBLedRuntimeOptions {
  constructor(options?: {
    gpioSlowdown?: number;
    daemon?: number;
    dropPrivileges?: number;
    doGpioInit?: boolean;
    dropPrivUser?: string | null;
    dropPrivGroup?: string | null;
  });
  
  gpioSlowdown: number;
  daemon: number;
  dropPrivileges: number;
  doGpioInit: boolean;
  dropPrivUser: string | null;
  dropPrivGroup: string | null;
}

export declare class Canvas {
  constructor(nativeCanvas: any);
  
  setPixel(x: number, y: number, r: number, g: number, b: number): void;
  setPixels(x: number, y: number, width: number, height: number, colors: number[][]): void;
  fill(r: number, g: number, b: number): void;
  clear(): void;
  getSize(): { width: number; height: number };
  setPixelBuffer(x: number, y: number, width: number, height: number, buffer: Buffer): void;
  getPixelBuffer(): Buffer;
  
  readonly width: number;
  readonly height: number;
}

export declare class RGBMatrix {
  constructor(optionsOrRows: RGBMatrixOptions | number, chained?: number, parallel?: number);
  
  createOffscreenCanvas(): Canvas;
  getCanvas(): Canvas;
  swapOnVSync(canvas: Canvas): Canvas;
  getSize(): { width: number; height: number };
  
  brightness: number;
  
  readonly width: number;
  readonly height: number;
  
  static create(rows: number, chained: number, parallel: number): RGBMatrix;
  static createFromOptions(options: RGBMatrixOptions): RGBMatrix;
}

export { RGBMatrix, RGBMatrixOptions, RGBLedRuntimeOptions, Canvas };