// ============================================================
// POPPER OF DOORS — vin.cpp
// VIN entry via rotary encoder + display
// Characters cycled A-Z 0-9 (no I/O/Q)
// ============================================================

#include "vin.h"
#include "display.h"
#include "encoder.h"
#include "config.h"

// Valid VIN chars (no I, O, Q)
static const char VIN_CHARS[] = "ABCDEFGHJKLMNPRSTUVWXYZ0123456789";
static const int  VIN_CHARS_LEN = sizeof(VIN_CHARS) - 1;

static int charIndex(char c) {
  for (int i = 0; i < VIN_CHARS_LEN; i++) {
    if (VIN_CHARS[i] == c) return i;
  }
  return 0;
}

bool VIN::enterVin(char* outVin) {
  char vin[18] = {0};
  int  pos     = 0;                // current char position
  int  cidx    = 0;                // current char index in VIN_CHARS
  bool editing = true;
  unsigned long lastBlink = 0;
  bool blink = true;

  Display::drawVinPrompt(vin, "Turn to select char");

  while (editing) {
    Encoder::update();

    // Turn to cycle character
    int d = Encoder::getDelta();
    if (d != 0 && pos < 17) {
      cidx = (cidx + d + VIN_CHARS_LEN) % VIN_CHARS_LEN;
      vin[pos] = VIN_CHARS[cidx];
      vin[pos + 1] = '\0';
      Display::drawVinPrompt(vin, "Press to confirm char");
    }

    // Click = confirm current char, advance
    if (Encoder::wasClicked()) {
      if (pos < 17) {
        if (vin[pos] == '\0') vin[pos] = VIN_CHARS[cidx]; // ensure set
        pos++;
        vin[pos] = '\0';
        cidx = 0;
        if (pos == 17) {
          // All 17 chars entered — show confirm screen
          Display::drawVinPrompt(vin, "Hold to confirm VIN");
        } else {
          Display::drawVinPrompt(vin, "Turn to select next char");
        }
      }
    }

    // Hold = backspace
    if (Encoder::isHeld() && pos > 0) {
      delay(600); // let hold register
      pos--;
      vin[pos] = '\0';
      cidx = 0;
      Display::drawVinPrompt(vin, "Backspace");
      delay(300);
    }

    // Long hold = confirm (if 17 chars) or cancel (if 0 chars)
    if (Encoder::wasLongHeld()) {
      if (pos == 17 && VIN::validate(vin)) {
        strncpy(outVin, vin, 17);
        outVin[17] = '\0';
        return true;
      } else if (pos == 0) {
        return false; // cancelled
      } else if (pos == 17) {
        Display::drawVinPrompt(vin, "Invalid VIN — check entries");
        delay(1500);
      }
    }

    delay(5);
  }
  return false;
}

bool VIN::validate(const char* vin) {
  if (!vin || strlen(vin) != 17) return false;
  for (int i = 0; i < 17; i++) {
    char c = toupper(vin[i]);
    if (c == 'I' || c == 'O' || c == 'Q') return false;
    if (!isalnum(c)) return false;
  }
  return true;
}

struct WmiEntry { const char* prefix; const char* make; };
static const WmiEntry wmiTable[] = {
  { "JT",  "Toyota" },  { "JTH", "Lexus" },   { "JTJ", "Lexus" },
  { "JHM", "Honda" },   { "JH4", "Acura" },   { "1HG", "Honda" },
  { "5FN", "Honda" },   { "JN1", "Nissan" },  { "JN8", "Nissan" },
  { "1N4", "Nissan" },  { "JF1", "Subaru" },  { "JF2", "Subaru" },
  { "4S3", "Subaru" },  { "JM1", "Mazda" },   { "JM3", "Mazda" },
  { "JA3", "Mitsubishi"},{"JA4", "Mitsubishi"},
  { "WVW", "VW" },      { "WV2", "VW" },      { "1VW", "VW" },
  { "WAU", "Audi" },    { "WA1", "Audi" },
  { "WBA", "BMW" },     { "WBX", "BMW" },     { "5UX", "BMW" },
  { "WDB", "Mercedes"}, { "WDD", "Mercedes"},
  { "TMB", "Skoda" },   { "VSS", "Seat" },
  { "VF1", "Renault" }, { "VF3", "Peugeot" }, { "VF7", "Citroen"},
  { nullptr, nullptr }
};

void VIN::decodeMake(const char* vin, char* out, size_t len) {
  // Try 3-char then 2-char WMI
  for (int pass = 3; pass >= 2; pass--) {
    for (int i = 0; wmiTable[i].prefix; i++) {
      if (strncmp(vin, wmiTable[i].prefix, pass) == 0 &&
          strlen(wmiTable[i].prefix) == (size_t)pass) {
        strncpy(out, wmiTable[i].make, len - 1);
        out[len - 1] = '\0';
        return;
      }
    }
  }
  strncpy(out, "Unknown", len - 1);
}

void VIN::decodeYear(const char* vin, char* out, size_t len) {
  char c = toupper(vin[9]);
  int year = 0;
  if      (c >= 'A' && c <= 'H') year = 1980 + (c - 'A');
  else if (c >= 'J' && c <= 'N') year = 1988 + (c - 'J');
  else if (c == 'P')              year = 1993;
  else if (c >= 'R' && c <= 'V') year = 1994 + (c - 'R');
  else if (c == 'W')              year = 1998;
  else if (c == 'X')              year = 1999;
  else if (c == 'Y')              year = 2000;
  else if (c == '1')              year = 2001;
  else if (c >= '2' && c <= '9') year = 2002 + (c - '2');
  else if (c == 'A')              year = 2010;
  else if (c >= 'B' && c <= 'H') year = 2011 + (c - 'B');
  else if (c >= 'J' && c <= 'N') year = 2018 + (c - 'J');
  else if (c == 'P')              year = 2023;
  if (year > 0) snprintf(out, len, "%d", year);
  else          strncpy(out, "Unknown", len - 1);
}
