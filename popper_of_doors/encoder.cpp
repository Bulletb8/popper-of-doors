// ============================================================
// POPPER OF DOORS — encoder.cpp
// Non-blocking EC11 rotary encoder handler
// ============================================================

#include "encoder.h"
#include "config.h"

static volatile int  s_delta    = 0;
static int           s_lastCLK  = HIGH;
static bool          s_clicked  = false;
static bool          s_longHeld = false;
static bool          s_held     = false;
static unsigned long s_pressTime = 0;
static bool          s_prevBtn  = HIGH;

void Encoder::begin() {
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT,  INPUT_PULLUP);
  pinMode(ENC_BTN, INPUT_PULLUP);
}

void Encoder::update() {
  // Rotation
  int clk = digitalRead(ENC_CLK);
  if (clk != s_lastCLK && clk == LOW) {
    int dt = digitalRead(ENC_DT);
    s_delta += (dt == HIGH) ? +1 : -1;
  }
  s_lastCLK = clk;

  // Button
  int btn = digitalRead(ENC_BTN);
  unsigned long now = millis();

  if (btn == LOW && s_prevBtn == HIGH) {
    // Press start
    s_pressTime = now;
    s_held      = false;
    s_longHeld  = false;
  }

  if (btn == LOW && s_prevBtn == LOW) {
    unsigned long held = now - s_pressTime;
    if (held > 1500 && !s_longHeld) {
      s_longHeld = true;
      s_held     = false;
    } else if (held > 600 && !s_held && !s_longHeld) {
      s_held = true;
    }
  }

  if (btn == HIGH && s_prevBtn == LOW) {
    // Released
    unsigned long held = now - s_pressTime;
    if (!s_held && !s_longHeld && held < 600) {
      s_clicked = true;
    }
    s_held = false;
  }

  s_prevBtn = btn;
}

int Encoder::getDelta() {
  int d = s_delta;
  s_delta = 0;
  return d;
}

bool Encoder::wasClicked() {
  if (s_clicked) { s_clicked = false; return true; }
  return false;
}

bool Encoder::isHeld() {
  return s_held;
}

bool Encoder::wasLongHeld() {
  if (s_longHeld) { s_longHeld = false; return true; }
  return false;
}

void Encoder::resetEvents() {
  s_delta    = 0;
  s_clicked  = false;
  s_held     = false;
  s_longHeld = false;
}
