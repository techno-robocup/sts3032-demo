#include <Arduino.h>
#include <SMS_STS.h>

// ===========================================================================
//  STS3032 wheel-mode demo  --  official FEETECH FTServo library
//
//  Adapted from the recommended snippet for this ESP32 project: it uses
//  Serial2 for the servo bus so the USB serial monitor (Serial) stays free.
//
//  This demo is WRITE-ONLY -- it only sends speed commands, it never reads
//  servo telemetry. So it is immune to the half-duplex echo problem:
//    * servo spins  -> the ESP32's transmit path to the servo works.
//    * servo silent -> the problem is physical wiring, not software.
//
//  WIRING: ESP32 -> FE-URT-2 "UART" interface -> STS3032
//    ESP32 GPIO17 (TX2) ----> FE-URT-2 UART RX
//    ESP32 GPIO16 (RX2) <---- FE-URT-2 UART TX
//    ESP32 GND          <---> FE-URT-2 UART GND
//    FE-URT-2: USB-C for board power, servo supply on the power terminal,
//    STS3032 in the TTL (SCS/STS) servo connector.
//
//  NOTE: WheelMode() writes the servo's mode to EEPROM -- after this runs the
//  STS3032 stays in continuous-rotation mode and will spin nonstop. Keep the
//  output horn clear. Returning to the position demo needs the servo put
//  back into servo mode first.
// ===========================================================================

#define FIRST_ID 1                   // drive servo IDs FIRST_ID..LAST_ID
#define LAST_ID  4

constexpr int8_t PIN_RX = 16;        // ESP32 GPIO16 (RX2) <- FE-URT-2 UART TX
constexpr int8_t PIN_TX = 17;        // ESP32 GPIO17 (TX2) -> FE-URT-2 UART RX
constexpr int    SPEED  = 1000;      // wheel-mode speed (steps/s)

SMS_STS sts3032;

void setup() {
  Serial.begin(115200);                                // USB serial monitor
  delay(300);
  Serial.println();
  Serial.println(F("STS3032 wheel-mode demo (FTServo library)"));

  Serial2.begin(1000000, SERIAL_8N1, PIN_RX, PIN_TX);  // servo bus @ 1 Mbaud
  sts3032.pSerial = &Serial2;
  delay(50);

  // Put every servo on the bus into continuous-rotation (wheel) mode.
  for (int id = FIRST_ID; id <= LAST_ID; ++id) {
    sts3032.unLockEprom(id);
    sts3032.EnableTorque(id, 1);
    sts3032.WheelMode(id);
    sts3032.writeByte(id, SMS_STS_MODE, 1);
    sts3032.LockEprom(id);
  }

  Serial.println(F("Setup done -- the servos should start spinning."));
}

void loop() {
  Serial.println(F("-> forward"));
  for (int id = FIRST_ID; id <= LAST_ID; ++id) sts3032.WriteSpe(id, SPEED);
  delay(1000);

  Serial.println(F("-> reverse"));
  for (int id = FIRST_ID; id <= LAST_ID; ++id) sts3032.WriteSpe(id, -SPEED);
  delay(1000);
}
