# Popper of Doors
### Software by BulletB8 & Jett

RKE (Remote Keyless Entry) door unlock tool built on ESP32-S3 with TFT display and rotary encoder.

---

## Hardware

| Component | Details |
|-----------|---------|
| MCU | ESP32-S3 |
| Display | ST7789 240x240 TFT *or* GC9A01 1.28" round (set in config.h) |
| Input | EC11 rotary encoder with push button |
| Radio | CC1101 sub-GHz module (315 / 433.92 / 868 MHz) |
| Storage | Micro SD card module |

---

## Wiring

```
TFT Display (SPI)
  CS   → GPIO 10
  DC   → GPIO 9
  RST  → GPIO 8
  SCLK → GPIO 12
  MOSI → GPIO 11
  BL   → GPIO 13

Rotary Encoder (EC11)
  CLK  → GPIO 14
  DT   → GPIO 15
  BTN  → GPIO 16
  GND  → GND
  VCC  → 3.3V

CC1101 Radio (SPI)
  CS   → GPIO 5
  GDO0 → GPIO 4
  GDO2 → GPIO 6
  SCLK → GPIO 12  (shared SPI bus)
  MOSI → GPIO 11
  MISO → GPIO 13  (check board)

SD Card (SPI)
  CS   → GPIO 7
```

---

## Features

*Authorization gate:* VIN must be entered before any radio operation.
The VIN is validated (17 chars, no I/O/Q), decoded to make/year,
and the correct frequency profile is loaded automatically.
All operations are logged to /logs/popper.csv on the SD card.

| Menu Item | Function |
|-----------|----------|
| Scan & Capture | Listen for real fob signal and capture it |
| Replay Signal | Retransmit the captured signal |
| Targeted Sweep | Cycle through known code range for the make/year |
| Toggle Frequency | Switch between primary and alternate frequency |
| Vehicle Info | Show decoded VIN, make, year, freq, protocol |
| Re-enter VIN | Change target vehicle |
| Exit / Sleep | Dim display, power down radio |

---

## Frequency profiles

| Make | Primary | Alternate | Code type |
|------|---------|-----------|-----------|
| Toyota / Lexus | 315 MHz | 433.92 MHz | KeeLoq rolling |
| Honda / Acura | 315 MHz | 433.92 MHz | Rolling |
| Nissan / Infiniti | 315 MHz | 433.92 MHz | ASK/OOK rolling |
| Mazda / Subaru | 315 MHz | 433.92 MHz | FSK rolling |
| VW / Audi / Skoda / Seat | 433.92 MHz | 868 MHz | KeeLoq rolling |
| BMW | 433.92 MHz | 868 MHz | Proprietary rolling |
| Mercedes | 433.92 MHz | 433.92 MHz | Proprietary rolling |

---

## Encoder controls

| Action | Result |
|--------|--------|
| Turn | Scroll menu / cycle character |
| Click | Select / confirm character |
| Hold (600ms) | Backspace |
| Long hold (1500ms) | Confirm VIN / cancel |

---

## Libraries required (Arduino IDE)

- TFT_eSPI (by Bodmer) — configure User_Setup.h for your display
- ELECHOUSE_CC1101_SRC_DRV
- SD (built-in)
- SPI (built-in)

---

## Config

Edit `config.h` to:
- Select display type (ST7789 or GC9A01)
- Adjust GPIO pin assignments to match your board
- Set boot logo duration

---

## Audit log format

```
millis,VIN,make,year,action,detail
12345,1HGBH41JXMN109186,Honda,1991,VIN_AUTH,Authorized
23456,1HGBH41JXMN109186,Honda,1991,SCAN_START,Listening
34567,1HGBH41JXMN109186,Honda,1991,CAPTURED,8 bytes @ 315.00 MHz
```

---

*Software by BulletB8 & Jett*
