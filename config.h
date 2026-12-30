#ifndef CONFIG_H
#define CONFIG_H

//========================
// VERSION
//========================

#define PROJECT_NAME    "Smart Nanny"
#define PROJECT_VERSION "2.2"

//========================
// SENSOR (HC-SR04)
//========================

#define TRIG_PIN 5
#define ECHO_PIN 18

//========================
// DFPLAYER MINI
// RX/TX as seen by ESP32:
//   ESP32 TX (17) → DFPlayer RX (via 1kΩ resistor)
//   ESP32 RX (16) ← DFPlayer TX
//========================

#define DFPLAYER_RX   16
#define DFPLAYER_TX   17
#define DFPLAYER_BAUD 9600

//========================
// IR LED
//========================

#define IR_LED_PIN 4

//========================
// BUZZER
// Active or passive buzzer on GPIO 25.
// Change BUZZER_PIN if wired to a different pin.
// ESP32 Core v3.x: uses ledcAttach(pin, freq, res) — no channel number needed.
//========================

#define BUZZER_PIN   25

//========================
// DEFAULT SETTINGS
//========================

#define DEFAULT_DISTANCE_LIMIT 30   // cm
#define DEFAULT_WARNING_TIME   10   // seconds
#define DEFAULT_VOLUME         30   // 0–30, max for loud warning

//========================
// WARNING INTEGRITY
// After WARNING_LIMIT warnings, TV is turned off.
// WARNING_COOLDOWN_MS is the delay between warnings
// during which the child can leave without another warning.
//========================

#define WARNING_LIMIT        3      // Warnings before TV is enforced off
#define WARNING_COOLDOWN_MS  10000  // 10 seconds between warnings

//========================
// WIFI
//========================

#define WIFI_TIMEOUT 8000   // ms (5-10s before starting AP mode)

//========================
// WEB SERVER
//========================

#define WEB_PORT 80

//========================
// AUDIO TRACKS
// All files must be in /mp3/ folder on SD card.
// Currently only 0001.mp3 is present — all tracks
// redirect to TRACK_WELCOME (1) in player.cpp.
// Add more .mp3 files to enable distinct sounds.
//========================

#define TRACK_WELCOME   1  // 0001.mp3 — only file on SD card
#define TRACK_WARNING   2  // 0002.mp3 (missing → plays 0001.mp3)
#define TRACK_COUNTDOWN 3  // 0003.mp3 (missing → plays 0001.mp3)
#define TRACK_TV_OFF    4  // 0004.mp3 (missing → plays 0001.mp3)
#define TRACK_SAFE      5  // 0005.mp3 (missing → plays 0001.mp3)

//========================
// SYSTEM STATES
// Defined in state.h — do not redefine here.
//========================

#endif