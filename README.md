# TricolorEPD

A lightweight, pixel-perfect C++ Arduino library for **160x296 SSD1680** tri-color (Black/White/Red) e-Paper / e-Ink displays.

Built on top of the popular `Adafruit_GFX` engine, **TricolorEPD** directly drives the display via raw hardware SPI sequences. It was specifically created to fix memory alignment shifts, "half-screen distortion", and noise bugs commonly found when driving 160x296 panels with generic libraries (such as GxEPD2 or Adafruit_EPD).


## Features

- **Pixel-Perfect Alignment:** Specifically tuned for $160 \times 296$ physical matrix resolution with correct X/Y RAM window configurations (`0x44` / `0x45`).
- **Adafruit_GFX Compatible:** Draw lines, circles, shapes, and custom fonts using familiar `Adafruit_GFX` functions.
- **Tri-Color Support:** Dedicated black and red framebuffers (`0x0000` for Black, `0xF800` for Red, `0xFFFF` for White).
- **Auto Rotation & Mirroring Fix:** Handled inside `drawPixel()` to ensure correct orientation in landscape/portrait modes.
- **Deep Sleep Preservation:** Automatically enters deep sleep (`0x10`) after refreshing to protect the e-Paper panel.

---

## Hardware Compatibility

- **Display Controller:** SSD1680 (Tri-color B/W/R)
- **Resolution:** 160x296 pixels
- **Tested Microcontrollers:** ESP32-C6 (SuperMini), ESP32-S3, ESP32-D0WD, and standard Arduino-compatible SPI boards.