#pragma once
#include <Arduino.h>

// CC1101 sub-GHz radio wrapper
namespace Radio {
  struct Profile {
    const char* make;
    float       freqMHz;
    float       altFreqMHz;
    uint32_t    baudRate;
    uint8_t     modulation;   // 0=ASK/OOK 1=GFSK 2=FSK
    bool        rollingCode;
    const char* notes;
  };

  bool            begin();
  const Profile*  profileForMake(const char* make);
  bool            setFreq(float mhz, uint8_t modulation, uint32_t baud);
  uint8_t         receive(uint8_t* buf, uint8_t maxLen, uint32_t timeoutMs);
  bool            send(const uint8_t* data, uint8_t len, int repeat = 3);
  void            powerDown();
}
