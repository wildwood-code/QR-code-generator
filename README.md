# QR Code Generator

A lightweight desktop QR code generator built with C++17 and wxWidgets. Type or paste any text or URL to generate a live, standards-compliant QR code ready to copy to the clipboard or export as PNG or SVG.

![Screenshot](docs/QRCG-screenshot.png)

## Features
- **Live Preview:** Instant double-buffered rendering with a standard 4-module quiet zone.
- **Clipboard Copy:** Copy the rendered QR code directly to the Windows clipboard as a bitmap.
- **PNG & SVG Export:** Save crisp raster (`.png`) or scalable vector (`.svg`) files.

## Building from Source

### Prerequisites
- C++17 compatible compiler (MSVC, GCC, or Clang)
- [CMake](https://cmake.org) 3.16 or newer
- [wxWidgets](https://wxwidgets.org) 3.2+

### CMake Build
```bash
git clone https://github.com/wildwood-code/QR-code-generator.git
cd QR-code-generator
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## License & Acknowledgments
- Released under the **MIT License** (see `LICENSE`).
- QR code encoding powered by [Project Nayuki's QR Code generator](https://github.com/nayuki/QR-Code-generator) (MIT License).
