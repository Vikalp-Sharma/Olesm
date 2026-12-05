<div align="center">

# Olesm (`OLED.h`)

*Minimal, zero-dependency **SSD1306 128×64 I²C OLED** graphics & text library built purely on Arduino `Wire`.*

[![Platform](https://img.shields.io/badge/Platform-RP2040%20%7C%20ESP32%20%7C%20ESP8266%20%7C%20AVR-00979D?style=for-the-badge&logo=arduino&logoColor=white)](OLED.h)
[![Version](https://img.shields.io/badge/Version-1.1.0-blue?style=for-the-badge)](library.properties)
[![License](https://img.shields.io/badge/License-All%20Rights%20Reserved-red?style=for-the-badge)](LICENSE)

[TL;DR](#tldr) • [Features](#features) • [Render Flow](#rendering-flow) • [Wiring](#wiring-xiao-rp2040--ssd1306) • [Quickstart](#quickstart) • [API Reference](#api-reference) • [License](#license)

</div>

---

## TL;DR

**Olesm** drives standard `0x3C` SSD1306 **128×64 I²C OLED** panels with zero heavy dependencies (`Adafruit_GFX` / `U8g2` not required) using a 1024-byte zero-initialized frame buffer and `400 kHz` Fast Mode I²C.

- **Cross-architecture `Wire`**: Supports **XIAO RP2040** (`D4`/`D5`), **ESP32**, **ESP8266**, and **AVR** boards with runtime `o.pin(sda, scl)` remapping.
- **Safe & lazy init**: `begin()` initializes cleanly, while `pixel()`, `line()`, `display()`, and `brightness()` lazily initialize if called directly, with `nullptr` & right-edge clipping guards.
- **Complete primitive suite**: `5×7` bitmap ASCII (`32–126`), Bresenham lines, boxes, midpoint circles (`r >= 0`), raw pixels, and `1024`-byte bitmap arrays.

---

## Features

| Specification | Detail |
| :--- | :--- |
| **Display Controller** | SSD1306 (`0x3C` I²C address) at `400 kHz` Fast Mode |
| **Resolution & Buffer** | `128 × 64` pixels (`1024`-byte zeroed page-major RAM buffer) |
| **Text Renderer** | Built-in `5×7` ASCII font (`32–126`), right-edge clipping (`curX >= 128`) & `nullptr` safe |
| **Drawing Primitives** | `pixel`, `line` (Bresenham), `box`, `circle` (midpoint, `r >= 0`), `raw`, `arr` |
| **Brightness** | `0–10` linear contrast scale (`0x00–0xFF`) |
| **Dependencies** | Arduino built-in `Wire` only |

---

## Rendering Flow

```mermaid
flowchart LR
    Init["begin() or pin(sda, scl)"] --> Wire["Cross-Arch Wire Setup (400 kHz)"]
    Wire --> SSD["SSD1306 Init Sequence (0x3C)"]
    Draw["write / box / circle / pixel / line / arr"] --> Buf["1024B Page-Major RAM Buffer"]
    Buf -->|"auto-flush or display()"| GDDRAM["I2C Burst -> SSD1306 GDDRAM"]
```

---

## Wiring (`XIAO RP2040` → `SSD1306`)

```text
XIAO RP2040     SSD1306 OLED (0x3C)
───────────     ──────────────────
3.3V        ->  VCC
GND         ->  GND
D4 (SDA)    ->  SDA
D5 (SCL)    ->  SCL
```

> Override default I²C pins at any time with `o.pin(sda, scl)` (AVR uses fixed hardware I²C pins).

---

## Quickstart

```bash
git clone https://github.com/Vikalp-Sharma/Olesm.git
```

Copy `Olesm/` into `~/Documents/Arduino/libraries/Olesm/` and run [`examples/basic_demo/basic_demo.ino`](examples/basic_demo/basic_demo.ino):

```cpp
#include <OLED.h>

oled o;

void setup() {
  // Optional: o.pin(6, 7);   // Custom SDA / SCL pins on RP2040 / ESP32 / ESP8266
  o.begin();                  // Initialize I2C & clear OLED

  o.write(0, 0, "Hello!");    // Draws 5x7 text & flushes to OLED
  o.box(10, 10, 50, 30);      // Hollow rectangle (auto-flushed)
  o.circle(20);               // Centered circle r=20 (auto-flushed)
  o.brightness(7);            // Contrast 0..10
}

void loop() {}
```

---

## API Reference

| Method | Flushes Automatically? | Description |
| :--- | :--- | :--- |
| `o.begin()` | Yes (clears screen) | Initialize `Wire` (`400 kHz`) and SSD1306 registers |
| `o.pin(sda, scl)` | Yes | Override I²C SDA/SCL pins and re-initialize |
| `o.clear()` | No | Zero the 1024-byte RAM buffer (call `o.display()` to push) |
| `o.display()` | Yes | Flush the 1024-byte RAM buffer to GDDRAM |
| `o.write(x, y, str)` | Yes | Draw null-terminated `5×7` ASCII string with edge clipping |
| `o.box(x1, y1, x2, y2)` | Yes | Draw hollow axis-aligned rectangle |
| `o.circle(radius)` | Yes | Draw centered hollow circle (`radius >= 0`) |
| `o.circle(cx, cy, radius)` | Yes | Draw hollow circle at `(cx, cy)` |
| `o.brightness(level)` | Immediate command | Set contrast `0..10` |
| `o.arr(img)` | Yes | Blit a 1024-byte page-major monochrome bitmap (`nullptr`-safe) |
| `o.raw(x, y)` | Yes | Turn on one pixel and push immediately |
| `o.pixel(x, y, on = true)` | No | Set or clear one pixel in RAM (batch with `o.display()`) |
| `o.line(x0, y0, x1, y1)` | No | Draw Bresenham line in RAM (batch with `o.display()`) |

---

## Board Setup (Arduino IDE)

Install the **Raspberry Pi Pico / RP2040 (`arduino-pico` by Earle Philhower)** board package for **Seeed XIAO RP2040**, or select any ESP32 / ESP8266 / AVR target.

---

## License

Copyright (c) 2026 Vikalp Sharma. **All Rights Reserved.**  
Strict No-Copy Proprietary License — copying, redistribution, modification, or derivative use is strictly prohibited without prior written permission. See [`LICENSE`](LICENSE).
