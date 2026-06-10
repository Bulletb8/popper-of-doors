#pragma once
#include <Arduino.h>

namespace Logger {
  bool begin();
  void log(const char* vin, const char* make, const char* year,
           const char* action, const char* detail);
}
