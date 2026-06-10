// ============================================================
// POPPER OF DOORS — radio.cpp
// CC1101 sub-GHz radio wrapper
// ============================================================

#include "radio.h"
#include "config.h"
#include <ELECHOUSE_CC1101_SRC_DRV.h>

static const Radio::Profile profiles[] = {
  { "Toyota",     315.0f, 433.92f, 2000, 2, true,  "KeeLoq rolling — 315 US/JP, 433 EU" },
  { "Lexus",      315.0f, 433.92f, 2000, 2, true,  "Same as Toyota" },
  { "Honda",      315.0f, 433.92f, 2000, 2, true,  "Rolling code OOK" },
  { "Acura",      315.0f, 433.92f, 2000, 2, true,  "Same as Honda" },
  { "Nissan",     315.0f, 433.92f, 2000, 0, true,  "ASK/OOK rolling" },
  { "Infiniti",   315.0f, 433.92f, 2000, 0, true,  "Same as Nissan" },
  { "Mazda",      315.0f, 433.92f, 2000, 2, true,  "FSK rolling" },
  { "Subaru",     315.0f, 433.92f, 2000, 2, true,  "FSK rolling" },
  { "Mitsubishi", 315.0f, 433.92f, 2000, 2, false, "Fixed on pre-2005 models" },
  { "VW",         433.92f,868.0f,  2000, 2, true,  "KeeLoq — 868 on Golf 8+" },
  { "Audi",       433.92f,868.0f,  2000, 2, true,  "Same as VW" },
  { "Skoda",      433.92f,433.92f, 2000, 2, true,  "KeeLoq VAG" },
  { "Seat",       433.92f,433.92f, 2000, 2, true,  "KeeLoq VAG" },
  { "BMW",        433.92f,868.0f,  2000, 2, true,  "Proprietary rolling — 868 post-2018" },
  { "Mercedes",   433.92f,433.92f, 2000, 2, true,  "Proprietary rolling" },
  { "Renault",    433.92f,433.92f, 2000, 2, true,  "KeeLoq" },
  { "Peugeot",    433.92f,433.92f, 2000, 2, true,  "KeeLoq" },
  { "Citroen",    433.92f,433.92f, 2000, 2, true,  "KeeLoq" },
  { nullptr,      433.92f,315.0f,  2000, 2, true,  "Generic fallback" },
};

bool Radio::begin() {
  ELECHOUSE_cc1101.Init();
  return true;
}

const Radio::Profile* Radio::profileForMake(const char* make) {
  for (int i = 0; profiles[i].make; i++) {
    if (strcasecmp(profiles[i].make, make) == 0) return &profiles[i];
  }
  return &profiles[ sizeof(profiles)/sizeof(profiles[0]) - 1 ];
}

bool Radio::setFreq(float mhz, uint8_t modulation, uint32_t baud) {
  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setMHZ(mhz);
  ELECHOUSE_cc1101.setModulation(modulation);
  ELECHOUSE_cc1101.setDRate(baud / 1000.0f);
  ELECHOUSE_cc1101.setCCMode(1);
  ELECHOUSE_cc1101.setChannel(0);
  ELECHOUSE_cc1101.setSyncMode(0);
  ELECHOUSE_cc1101.setLengthConfig(0);
  ELECHOUSE_cc1101.setPacketLength(64);
  ELECHOUSE_cc1101.setPktFormat(3);
  return true;
}

uint8_t Radio::receive(uint8_t* buf, uint8_t maxLen, uint32_t timeoutMs) {
  ELECHOUSE_cc1101.SetRx();
  unsigned long t = millis();
  while (millis() - t < timeoutMs) {
    if (ELECHOUSE_cc1101.CheckRxFifo(100)) {
      uint8_t len = ELECHOUSE_cc1101.ReceiveData(buf);
      if (len > 0 && len <= maxLen) return len;
    }
  }
  return 0;
}

bool Radio::send(const uint8_t* data, uint8_t len, int repeat) {
  ELECHOUSE_cc1101.SetTx();
  for (int i = 0; i < repeat; i++) {
    ELECHOUSE_cc1101.SendData((uint8_t*)data, len);
    delay(40);
  }
  ELECHOUSE_cc1101.SetRx();
  return true;
}

void Radio::powerDown() {
  ELECHOUSE_cc1101.SetRx(); // low-power idle
}
