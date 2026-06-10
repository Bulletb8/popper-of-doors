// ============================================================
// POPPER OF DOORS — display.cpp
// TFT display driver wrapper (ST7789 or GC9A01)
// Software by BulletB8 & Jett
// ============================================================

#include "display.h"
#include "config.h"
#include <TFT_eSPI.h>

static TFT_eSPI tft = TFT_eSPI();

// ---- Skull bitmap (32x32, 1bpp, drawn pixel by pixel) ----
// Simple ASCII-art style skull rendered with drawPixel
static void drawSkull(int cx, int cy, uint16_t col, int scale = 4) {
  // 16x16 skull pattern — scaled up
  static const uint16_t skull[16] = {
    0b0111111111111110,
    0b1111111111111111,
    0b1111111111111111,
    0b1110011001100111,  // eye sockets
    0b1100011001100011,
    0b1100011001100011,
    0b1110011001100111,
    0b1111111111111111,
    0b0111111111111110,
    0b0011111111111100,
    0b0011111111111100,
    0b0011010110101100,  // teeth
    0b0011010110101100,
    0b0001010110100100,
    0b0000111111110000,
    0b0000000000000000,
  };
  int rows = 16, cols = 16;
  int startX = cx - (cols * scale) / 2;
  int startY = cy - (rows * scale) / 2;
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      if (skull[r] & (1 << (15 - c))) {
        tft.fillRect(startX + c * scale, startY + r * scale, scale, scale, col);
      }
    }
  }
}

void Display::begin() {
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(COL_BG);

  // Backlight
  pinMode(TFT_BL, OUTPUT);
  analogWrite(TFT_BL, 200);
}

void Display::splashScreen() {
  tft.fillScreen(COL_BG);

  // Skull centred in top half
  drawSkull(TFT_WIDTH / 2, TFT_HEIGHT / 2 - 40, COL_SKULL, 4);

  // Title
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(COL_ACCENT, COL_BG);
  tft.setTextFont(4);
  tft.setTextSize(1);
  tft.drawString("POPPER", TFT_WIDTH / 2, TFT_HEIGHT / 2 + 30);
  tft.drawString("OF DOORS", TFT_WIDTH / 2, TFT_HEIGHT / 2 + 55);

  // Credit line
  tft.setTextColor(COL_DIMGREY, COL_BG);
  tft.setTextFont(2);
  tft.drawString("Software by", TFT_WIDTH / 2, TFT_HEIGHT / 2 + 82);
  tft.setTextColor(COL_ORANGE, COL_BG);
  tft.drawString("BulletB8 & Jett", TFT_WIDTH / 2, TFT_HEIGHT / 2 + 98);

  // Loading bar
  tft.drawRect(20, TFT_HEIGHT - 28, TFT_WIDTH - 40, 10, COL_DIMGREY);
  for (int i = 0; i <= 100; i += 2) {
    int w = (int)((TFT_WIDTH - 42) * (i / 100.0f));
    tft.fillRect(21, TFT_HEIGHT - 27, w, 8, COL_ACCENT);
    delay(BOOT_LOGO_MS / 50);
  }

  delay(500);
  tft.fillScreen(COL_BG);
}

void Display::clear(uint16_t colour) {
  tft.fillScreen(colour);
}

void Display::drawMenu(const char** items, int count, int selected, const char* title) {
  tft.fillScreen(COL_BG);

  // Title bar
  tft.fillRect(0, 0, TFT_WIDTH, 26, COL_ACCENT);
  tft.setTextDatum(ML_DATUM);
  tft.setTextColor(COL_TEXT, COL_ACCENT);
  tft.setTextFont(2);
  tft.drawString(title, 8, 13);

  // Menu items
  int itemH = 30;
  int startY = 32;
  for (int i = 0; i < count; i++) {
    int y = startY + i * itemH;
    if (i == selected) {
      tft.fillRect(0, y, TFT_WIDTH, itemH - 2, COL_ACCENT);
      tft.setTextColor(COL_TEXT, COL_ACCENT);
    } else {
      tft.setTextColor(COL_TEXT, COL_BG);
    }
    tft.setTextFont(2);
    tft.setTextDatum(ML_DATUM);
    tft.drawString(items[i], 10, y + itemH / 2 - 1);
  }

  // Encoder hint at bottom
  tft.setTextColor(COL_DIMGREY, COL_BG);
  tft.setTextFont(1);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Turn=scroll  Press=select", TFT_WIDTH / 2, TFT_HEIGHT - 8);
}

void Display::drawStatus(const char* line1, const char* line2,
                         const char* line3, uint16_t col) {
  tft.fillScreen(COL_BG);
  tft.setTextDatum(MC_DATUM);

  tft.setTextFont(2);
  tft.setTextColor(col, COL_BG);
  tft.drawString(line1, TFT_WIDTH / 2, TFT_HEIGHT / 2 - 20);

  if (line2) {
    tft.setTextColor(COL_TEXT, COL_BG);
    tft.drawString(line2, TFT_WIDTH / 2, TFT_HEIGHT / 2 + 4);
  }
  if (line3) {
    tft.setTextColor(COL_DIMGREY, COL_BG);
    tft.setTextFont(1);
    tft.drawString(line3, TFT_WIDTH / 2, TFT_HEIGHT / 2 + 24);
  }
}

void Display::drawProgress(const char* label, uint32_t current, uint32_t total) {
  // Only redraw progress area to avoid flicker
  tft.fillRect(0, TFT_HEIGHT / 2 - 10, TFT_WIDTH, 80, COL_BG);

  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.setTextFont(2);
  tft.drawString(label, TFT_WIDTH / 2, TFT_HEIGHT / 2 - 10);

  // Progress bar
  tft.drawRect(20, TFT_HEIGHT / 2 + 8, TFT_WIDTH - 40, 14, COL_DIMGREY);
  float pct = (total > 0) ? (float)current / total : 0;
  int w = (int)((TFT_WIDTH - 42) * pct);
  tft.fillRect(21, TFT_HEIGHT / 2 + 9, w, 12, COL_ACCENT);

  // Percentage
  char buf[16];
  snprintf(buf, sizeof(buf), "%d%%", (int)(pct * 100));
  tft.setTextColor(COL_ORANGE, COL_BG);
  tft.setTextFont(1);
  tft.drawString(buf, TFT_WIDTH / 2, TFT_HEIGHT / 2 + 32);

  // Code hex
  char hex[16];
  snprintf(hex, sizeof(hex), "0x%06X", (unsigned)current);
  tft.setTextColor(COL_DIMGREY, COL_BG);
  tft.drawString(hex, TFT_WIDTH / 2, TFT_HEIGHT / 2 + 46);
}

void Display::drawVinPrompt(const char* vin, const char* msg) {
  tft.fillScreen(COL_BG);

  tft.fillRect(0, 0, TFT_WIDTH, 26, COL_ACCENT);
  tft.setTextColor(COL_TEXT, COL_ACCENT);
  tft.setTextFont(2);
  tft.setTextDatum(ML_DATUM);
  tft.drawString("ENTER VIN", 8, 13);

  tft.setTextColor(COL_TEXT, COL_BG);
  tft.setTextFont(1);
  tft.setTextDatum(ML_DATUM);
  tft.drawString("17 chars  no I / O / Q", 8, 36);

  // VIN box
  tft.drawRect(8, 50, TFT_WIDTH - 16, 24, COL_DIMGREY);
  tft.setTextFont(2);
  tft.setTextColor(COL_GREEN, COL_BG);
  tft.setTextDatum(ML_DATUM);
  tft.drawString(vin, 12, 62);

  // Cursor
  int len = strlen(vin);
  if (len < 17) {
    int cx = 12 + len * 11;
    tft.fillRect(cx, 54, 2, 16, COL_ORANGE);
  }

  if (msg) {
    tft.setTextFont(1);
    tft.setTextColor(COL_ORANGE, COL_BG);
    tft.setTextDatum(ML_DATUM);
    tft.drawString(msg, 8, 84);
  }

  tft.setTextColor(COL_DIMGREY, COL_BG);
  tft.setTextFont(1);
  tft.setTextDatum(ML_DATUM);
  tft.drawString("Turn=char  Press=next", 8, 104);
  tft.drawString("Hold=backspace  2xHold=done", 8, 116);
}

void Display::drawInfo(const char* title, const char* body) {
  tft.fillScreen(COL_BG);
  tft.fillRect(0, 0, TFT_WIDTH, 26, COL_ACCENT);
  tft.setTextColor(COL_TEXT, COL_ACCENT);
  tft.setTextFont(2);
  tft.setTextDatum(ML_DATUM);
  tft.drawString(title, 8, 13);

  tft.setTextColor(COL_TEXT, COL_BG);
  tft.setTextFont(1);
  tft.setCursor(8, 32);
  tft.println(body);

  tft.setTextColor(COL_DIMGREY, COL_BG);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Press to continue", TFT_WIDTH / 2, TFT_HEIGHT - 10);
}

void Display::setBrightness(uint8_t pct) {
  int val = map(pct, 0, 100, 0, 255);
  analogWrite(TFT_BL, val);
}
