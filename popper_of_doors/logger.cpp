// ============================================================
// POPPER OF DOORS — logger.cpp
// SD card CSV audit logger
// ============================================================

#include "logger.h"
#include "config.h"
#include <SD.h>
#include <SPI.h>

bool Logger::begin() {
  if (!SD.begin(SD_CS)) return false;
  if (!SD.exists("/logs")) SD.mkdir("/logs");
  // Write header if new file
  if (!SD.exists(LOG_PATH)) {
    File f = SD.open(LOG_PATH, FILE_WRITE);
    if (f) {
      f.println("millis,VIN,make,year,action,detail");
      f.close();
    }
  }
  return true;
}

void Logger::log(const char* vin, const char* make, const char* year,
                 const char* action, const char* detail) {
  File f = SD.open(LOG_PATH, FILE_APPEND);
  if (!f) return;
  f.print(millis());  f.print(",");
  f.print(vin);       f.print(",");
  f.print(make);      f.print(",");
  f.print(year);      f.print(",");
  f.print(action);    f.print(",");
  f.println(detail);
  f.close();
}
