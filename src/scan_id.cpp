#include <Arduino.h>
#include "STServo.h"

// ===========================================================================
//  STS3032 bus scanner -- finds the ID of connected servos.
//
//  Scans at 1,000,000 baud only (the Feetech STS factory default).
//
//  Wire the servo to the ESP32 exactly as for the main demo (see main.cpp),
//  then flash this with:   pio run -e scan -t upload
//                          pio device monitor
//
//  It pings every ID 0..253 and reports which ones answer.
// ===========================================================================

constexpr int8_t   PIN_RX = 16;        // ESP32 GPIO16 (RX2) <- FE-URT-2 UART TX
constexpr int8_t   PIN_TX = 17;        // ESP32 GPIO17 (TX2) -> FE-URT-2 UART RX
constexpr uint32_t BAUD   = 1000000;   // Feetech STS factory default

STServo servo;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println(F("=== STS3032 bus scanner (1,000,000 baud) ==="));

  servo.begin(Serial2, BAUD, PIN_RX, PIN_TX);
  delay(50);

  int found = 0;
  for (uint16_t id = 0; id <= 253; id++) {
    if (servo.ping(static_cast<uint8_t>(id))) {
      Serial.print(F("  >>> FOUND servo  ID="));
      Serial.println(id);
      found++;
    }
    delay(2);
  }

  Serial.println();
  if (found == 0) {
    Serial.println(F("No servos found at 1,000,000 baud."));
    Serial.println(F("Check servo power, the FE-URT-2 UART wiring and level"));
    Serial.println(F("switch, and the TTL servo connector, then reset."));
  } else {
    Serial.print(F("Done -- "));
    Serial.print(found);
    Serial.println(F(" servo(s) found above."));
  }
}

void loop() {}
