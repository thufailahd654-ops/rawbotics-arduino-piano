# 🎹 Rawbotics Arduino Piano

A DIY piano built from scratch using Arduino Uno and a DFPlayer Mini module.
Play real piano notes with push buttons, watch LEDs light up on each press,
and hit the secret button for a Rick Roll disco party. 💀

---

## Features
- 7 playable piano keys (C4 to B4)
- Real piano audio via DFPlayer Mini and SD card
- LED lights up on each key press
- Secret song button with full disco chaser effect
- Built entirely on a breadboard with no PCB

---

## Components
- Arduino Uno
- DFPlayer Mini MP3 module
- 8x Push buttons
- 7x LEDs
- 7x 220Ω resistors
- 1x 1kΩ resistor (DFPlayer RX line)
- SD card (FAT32 formatted)
- Speaker
- Breadboard and jumper wires

---

## Wiring

### DFPlayer Mini
| DFPlayer Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TX | Pin 10 |
| RX | Pin 11 (via 1kΩ resistor) |
| SPK+ | Speaker + |
| SPK- | Speaker - |

### Buttons
| Key | Pin |
|---|---|
| C4 | 3 |
| D4 | 4 |
| E4 | 5 |
| F4 | 7 |
| G4 | 8 |
| A4 | 9 |
| B4 | 12 |
| SONG | 2 |

### LEDs
| Key | Pin |
|---|---|
| C4 | A0 |
| D4 | A1 |
| E4 | A2 |
| F4 | A3 |
| G4 | A4 |
| A4 | A5 |
| B4 | 1 |

---

## SD Card Setup
- Format as FAT32
- Name files exactly:
  - 001.wav — C4
  - 002.wav — D4
  - 003.wav — E4
  - 004.wav — F4
  - 005.wav — G4
  - 006.wav — A4
  - 007.wav — B4
  - 008.wav — Your song (Rick Roll 👀)

---

## Library
Install via Arduino IDE Library Manager:
- DFRobotDFPlayerMini by DFRobot

---

## How to Use
1. Upload rawbotics_piano.ino to Arduino Uno
2. Power via VIN pin with external supply (not USB)
3. Press any key to play its note
4. Hold button to keep LED on, release to turn off
5. Press SONG button for disco mode 🕺
6. Press any note button to stop the chaser

---

## Tunes to Try
Happy Birthday:
8 8 9 8 3 12 — 8 8 9 8 4 3 — 8 8 8 5 3 12 9 — 7 7 5 3 4 3

Harry Potter:
12 5 8 7 5 12 — 9 7 5 8 7 4 — 12 5 8 7 5 12 — 9 4

---

## Credits
Built by Thufail — Rawbotics
Instagram: @rawbotics.io
"Learn robotics. Build along."
