#pragma once
#include <Arduino.h>

// ============================================================
// EC11 Rotary Encoder — non-blocking polling
// Turn: scroll menu / change char
// Click: select / confirm
// Hold (>600ms): backspace / cancel
// Double hold (>1500ms): done / back
// ============================================================

namespace Encoder {
  void begin();
  void update();           // Call every loop iteration

  int  getDelta();         // +1 / -1 / 0 since last call
  bool wasClicked();       // Single press released
  bool isHeld();           // Held > 600ms (still held)
  bool wasLongHeld();      // Released after > 1500ms
  void resetEvents();
}
