/**
 * ============================================================
 *  OLED.h — Minimal SSD1306 128x64 I2C Library
 *  Optimised for Seeed Studio XIAO RP2040 (multi-arch safe)
 * ============================================================
 *  Dependency: built-in Wire only. No Adafruit, no U8g2.
 *
 *  Usage:
 *      oled o;
 *      o.pin(6, 7);           // optional — override SDA/SCL before begin()
 *      o.begin();
 *      o.write(0, 0, "Hello!");
 *      o.box(10, 10, 50, 30);
 *      o.circle(20);
 *      o.brightness(7);
 * ============================================================
 */

#ifndef OLED_H
#define OLED_H

#include <Arduino.h>
#include <Wire.h>

/* ── Hardware constants ─────────────────────────────────── */
#define OLED_I2C_ADDR   0x3C        // Default SSD1306 address (alt: 0x3D)
#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_PAGES      8           // 64 px / 8 bits per page

/* ── Default I2C pins per platform ──────────────────────── */
#if defined(D4) && defined(D5)
  #define OLED_DEFAULT_SDA D4
  #define OLED_DEFAULT_SCL D5
#elif defined(PIN_WIRE_SDA) && defined(PIN_WIRE_SCL)
  #define OLED_DEFAULT_SDA PIN_WIRE_SDA
  #define OLED_DEFAULT_SCL PIN_WIRE_SCL
#elif defined(SDA) && defined(SCL)
  #define OLED_DEFAULT_SDA SDA
  #define OLED_DEFAULT_SCL SCL
#elif defined(ESP32)
  #define OLED_DEFAULT_SDA 21
  #define OLED_DEFAULT_SCL 22
#else
  #define OLED_DEFAULT_SDA 4
  #define OLED_DEFAULT_SCL 5
#endif

/* ── Font metrics ───────────────────────────────────────── */
#define FONT_W          5           // Glyph columns
#define FONT_H          7           // Glyph rows
#define FONT_GAP        1           // Horizontal gap between chars
#define CHAR_W          (FONT_W + FONT_GAP)   // 6 px per character cell
#define CHAR_H          8                      // 8 px tall (fits one page)

/* ── I2C chunk size ─────────────────────────────────────── */
// Keep chunks <= 31 data bytes (+1 control byte = 32 B) for Wire compatibility.
#define I2C_CHUNK       31


/* ============================================================
 *  oled  — main display class
 * ============================================================ */
class oled {
public:
    /** Configure custom I2C pins and (re)initialise display. */
    void pin(int sda, int scl);

    /** Explicitly initialise I2C + SSD1306 and clear display. */
    void begin();

    /** Erase the frame buffer (doesn't push to display). */
    void clear();

    /** Push frame buffer to the physical display. */
    void display();

    /* ── High-level drawing ─────────────────────────────── */

    /** Render a null-terminated string starting at pixel (x, y) and push. */
    void write(int x, int y, const char* str);

    /** Draw a hollow rectangle and push. */
    void box(int x1, int y1, int x2, int y2);

    /** Draw a hollow circle centred on the display and push. */
    void circle(int radius);

    /** Draw a hollow circle centred at (cx, cy) and push. */
    void circle(int cx, int cy, int radius);

    /** Set display brightness 0 (dimmest) .. 10 (brightest). */
    void brightness(int level);

    /** Blit a 128x64 (1024-byte) horizontal-page bitmap and push. */
    void arr(const uint8_t* img);

    /* ── Low-level primitives ───────────────────────────── */

    /** Activate a single pixel at (x, y) and push to display. */
    void raw(int x, int y);

    /** Set or clear one pixel in RAM buffer. Call display() afterwards. */
    void pixel(int x, int y, bool on = true);

    /** Draw a Bresenham line into RAM buffer. Call display() afterwards. */
    void line(int x0, int y0, int x1, int y1);

private:
    uint8_t _buf[OLED_WIDTH * OLED_PAGES] = {};
    bool _ready     = false;
    bool _wireBegun = false;
    int  _sda       = OLED_DEFAULT_SDA;
    int  _scl       = OLED_DEFAULT_SCL;

    void _init();
    void _cmd(uint8_t c);
    void _cmd2(uint8_t c, uint8_t arg);
    void _data(const uint8_t* src, size_t len);
    void _drawChar(int x, int y, char c);
    void _circlePoints(int cx, int cy, int x, int y);
};

#endif // OLED_H
