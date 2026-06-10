#pragma once
#include <Arduino.h>

namespace Display {
  void begin();
  void splashScreen();          // BulletB8 + Jett boot logo with skull
  void clear(uint16_t colour = 0x0000);
  void drawMenu(const char** items, int count, int selected, const char* title);
  void drawStatus(const char* line1, const char* line2 = nullptr,
                  const char* line3 = nullptr, uint16_t col = 0xFFFF);
  void drawProgress(const char* label, uint32_t current, uint32_t total);
  void drawVinPrompt(const char* vin, const char* msg = nullptr);
  void drawInfo(const char* title, const char* body);
  void setBrightness(uint8_t pct); // 0-100
}
