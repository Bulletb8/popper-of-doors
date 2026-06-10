#pragma once
#include <Arduino.h>

// VIN entry, validation and decode
namespace VIN {
  bool      enterVin(char* outVin17);   // Blocks until confirmed or cancelled
  bool      validate(const char* vin);
  void      decodeMake(const char* vin, char* outMake, size_t len);
  void      decodeYear(const char* vin, char* outYear, size_t len);
  uint8_t   toCheckDigit(const char* vin); // Standard VIN check digit calc
}
