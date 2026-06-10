// ============================================================
// POPPER OF DOORS — config.h
// Hardware configuration — adjust pins to match your board
// Software by BulletB8 & Jett
// ============================================================
#pragma once

// ---- Display ----
// Uncomment ONE of these to match your screen:
#define DISPLAY_ST7789        // Rectangular 2.0" / 2.4" TFT
// #define DISPLAY_GC9A01     // Round 1.28" / 2.1" circular

#define TFT_WIDTH   240
#define TFT_HEIGHT  240       // 240 for round/square, 320 for rectangular

// SPI pins (ESP32-S3 defaults — adjust if your board differs)
#define TFT_CS    10
#define TFT_DC     9
#define TFT_RST    8
#define TFT_SCLK  12
#define TFT_MOSI  11
#define TFT_BL    13          // Backlight (PWM)

// ---- Rotary Encoder (EC11 or similar) ----
#define ENC_CLK   14          // CLK / A
#define ENC_DT    15          // DT  / B
#define ENC_BTN   16          // Push button (active LOW)

// ---- CC1101 Sub-GHz Radio ----
#define CC1101_CS   5
#define CC1101_GDO0 4
#define CC1101_GDO2 6

// ---- SD Card ----
#define SD_CS     7

// ---- Misc ----
#define BOOT_LOGO_MS  3000    // Splash screen duration
#define DEBOUNCE_MS   50
#define LOG_PATH      "/logs/popper.csv"

// ---- Colours (RGB565) ----
#define COL_BG        0x0000  // Black
#define COL_TEXT      0xFFFF  // White
#define COL_ACCENT    0xF800  // Red
#define COL_GREEN     0x07E0
#define COL_ORANGE    0xFD20
#define COL_DIMGREY   0x4208
#define COL_SKULL     0xFFFF  // White skull on splash
