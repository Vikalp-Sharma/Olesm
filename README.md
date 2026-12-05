# Olesm (`OLED.h`)

[![Platform](https://img.shields.io/badge/Platform-RP2040%20%7C%20ESP32%20%7C%20Arduino-00979D?style=for-the-badge&logo=arduino)](#)
[![Version](https://img.shields.io/badge/Version-1.1.0-blue?style=for-the-badge)](#)
[![License](https://img.shields.io/badge/License-All%20Rights%20Reserved-red?style=for-the-badge)](LICENSE)

A minimal, zero-external-dependency SSD1306 **128×64 I²C OLED** library using only the built-in Arduino `Wire` library. Optimised for **Seeed Studio XIAO RP2040** (`D4`/`D5`) with cross-platform support for ESP32, ESP8266, and AVR boards.

---

## Features

| Feature | Details |
|---|---|
| Protocol | I²C (`Wire`), `400 kHz` Fast Mode |
| Resolution | `128 × 64` px (`1024`-byte zero-initialized frame buffer) |
| Font | Built-in `5×7` bitmap ASCII (`32–126`), auto-clipped cleanly at edges |
| Graphics | `pixel`, `line` (Bresenham), `box`, `circle` (midpoint), `raw`, `arr` |
| Brightness | `0–10` linear contrast control (`0x00–0xFF`) |
| Dependencies | Built-in `Wire` only — no `Adafruit_GFX` or `U8g2` required |

---

## Wiring (`XIAO RP2040` -> `SSD1306`)

```text
XIAO RP2040     SSD1306 OLED (0x3C)
───────────     ──────────────────
3.3V        ->  VCC
GND         ->  GND
D4 (SDA)    ->  SDA
D5 (SCL)    ->  SCL
```

*(Override default I²C pins at runtime via `o.pin(sda, scl)` before or after `begin()`.)*

---

## Quick Start

```cpp
#include <OLED.h>

oled o;

void setup() {
  // Optional: o.pin(6, 7);   // Custom SDA / SCL pins
  o.begin();                  // Initialise I2C & SSD1306

  o.write(0, 0, "Hello!");    // Draws & pushes to display automatically
  o.box(10, 10, 50, 30);      // Hollow rectangle (auto-pushed)
  o.circle(20);               // Centered circle r=20 (auto-pushed)
  o.brightness(7);            // Contrast 0..10
}

void loop() {}
```

---

## API Reference

| Method | Auto-pushes to display? | Description |
|---|---|---|
| `o.begin()` | Yes (clears screen) | Initialise `Wire` at 400 kHz & SSD1306 startup sequence |
| `o.pin(sda, scl)` | Yes | Override I²C SDA/SCL pins and re-initialise |
| `o.clear()` | No | Zero the 1024-byte RAM frame buffer (call `o.display()` to push) |
| `o.display()` | Yes | Transfer the 1024-byte RAM buffer to GDDRAM |
| `o.write(x, y, str)` | Yes | Draw null-terminated `5×7` ASCII string |
| `o.box(x1, y1, x2, y2)` | Yes | Draw hollow axis-aligned rectangle |
| `o.circle(radius)` | Yes | Draw centered hollow circle (`r >= 0`) |
| `o.circle(cx, cy, radius)` | Yes | Draw hollow circle at `(cx, cy)` |
| `o.brightness(level)` | Immediate command | Set contrast `0..10` |
| `o.arr(img)` | Yes | Blit a 1024-byte page-major monochrome array |
| `o.raw(x, y)` | Yes | Activate one pixel and push immediately |
| `o.pixel(x, y, on = true)` | No | Set or clear one pixel in RAM (call `o.display()` manually) |
| `o.line(x0, y0, x1, y1)` | No | Draw Bresenham line in RAM (call `o.display()` manually) |

---

## Board Setup (Arduino IDE)

Install the **Raspberry Pi Pico / RP2040 (`arduino-pico` by Earle Philhower)** board package and select **Seeed XIAO RP2040** (or any Arduino / ESP32 / ESP8266 board).

---

## License

Copyright (c) 2026 Vikalp Sharma. **All Rights Reserved.**  
Strict No-Copy Proprietary License — copying, redistribution, modification, or derivative use is strictly prohibited without prior written permission. See [`LICENSE`](LICENSE).
