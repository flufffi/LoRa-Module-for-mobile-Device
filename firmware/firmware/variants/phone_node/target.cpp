#include <Arduino.h>
#include "target.h"

PhoneNodeBoard board;

RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, SPI);
WRAPPER_CLASS radio_driver(radio, board);

VolatileRTCClock rtc_clock;
SensorManager sensors;

// Quick look at the Core1262 from the outside. If it is dead, RadioLib needs many seconds to give up
// and nothing would tell me why. This takes 30 ms and prints on the USB serial port where to check
// my soldering.
static bool coreAnswers() {
  pinMode(P_LORA_NSS, OUTPUT);
  digitalWrite(P_LORA_NSS, HIGH);
  SPI.setPins(P_LORA_MISO, P_LORA_SCLK, P_LORA_MOSI);
  SPI.begin();

  // After a reset the SX1262 holds BUSY high for a few ms while it starts, then pulls it low.
  pinMode(P_LORA_BUSY, INPUT_PULLDOWN);
  pinMode(P_LORA_RESET, OUTPUT);
  digitalWrite(P_LORA_RESET, LOW);
  delay(2);
  digitalWrite(P_LORA_RESET, HIGH);

  bool busy_was_high = false;
  uint32_t start = millis();
  while (millis() - start < 30) {
    if (digitalRead(P_LORA_BUSY)) busy_was_high = true;
  }
  bool busy_is_low = !digitalRead(P_LORA_BUSY);

  // GetStatus: bits 4 - 6 of the answer are the chip mode, 2 = standby
  digitalWrite(P_LORA_NSS, LOW);
  SPI.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
  SPI.transfer(0xC0);
  uint8_t status = SPI.transfer(0x00);
  SPI.endTransaction();
  digitalWrite(P_LORA_NSS, HIGH);

  if (!busy_was_high) {
    Serial.println("Core1262: BUSY never goes high after a reset. Check 3V3 (Core pin 8), GND, RESET (P0.09 to Core pin 10) and BUSY (P0.29 to Core pin 9).");
    return false;
  }
  if (!busy_is_low) {
    Serial.println("Core1262: BUSY stays high. Check for a solder bridge at BUSY (P0.29 to Core pin 9) and the 3V3 supply (Core pin 8).");
    return false;
  }
  if ((status & 0x70) != 0x20) {
    Serial.printf("Core1262: BUSY and RESET are fine, but SPI returns 0x%02X. Check CS (P1.13 to Core pin 14), SCK (P1.11 to 13), MOSI (P1.15 to 12) and MISO (P0.02 to 11).\n", status);
    return false;
  }
  return true;
}

// DIO1 is the wire the SX1262 uses to say "packet received". If it is open, everything looks normal and
// sending works, but nothing ever arrives. So let the radio listen for a few ms (it does not send
// anything), which has to end with DIO1 going high.
static bool dio1Works() {
  pinMode(P_LORA_DIO_1, INPUT_PULLDOWN);    // an open pin has to read low
  if (radio.startChannelScan() != RADIOLIB_ERR_NONE) return true;   // no result, so nothing to complain about

  bool pin_went_high = false;
  bool radio_is_done = false;
  uint32_t start = millis();
  while (!radio_is_done && millis() - start < 200) {
    delay(2);
    int16_t result = radio.getChannelScanResult();                  // asks over SPI, not over DIO1
    radio_is_done = result == RADIOLIB_CHANNEL_FREE || result == RADIOLIB_LORA_DETECTED;
    pin_went_high = digitalRead(P_LORA_DIO_1);
  }

  radio.standby();
  radio.clearIrqFlags(RADIOLIB_SX126X_IRQ_ALL);                     // DIO1 goes low again
  delay(1);
  bool pin_is_low_again = !digitalRead(P_LORA_DIO_1);
  pinMode(P_LORA_DIO_1, INPUT);

  if (radio_is_done && !pin_went_high) {
    Serial.println("Core1262: the radio works, but DIO1 never goes high, so nothing can be received. Check DIO1 (P0.10 to Core pin 6).");
    return false;
  }
  if (!pin_is_low_again) {
    Serial.println("Core1262: the radio works, but DIO1 stays high, so nothing can be received. Check for a solder bridge at DIO1 (P0.10 to Core pin 6).");
    return false;
  }
  return true;
}

bool radio_init() {
  // Without a display a dead radio would just look like a dead board, so blink and keep trying.
  while (true) {
    // Three failed checks and RadioLib gets its chance anyway, in case my own check is wrong.
    for (int i = 0; i < 3 && !coreAnswers(); i++) {
      board.blinkFault(3);
    }
    if (radio.std_init(&SPI)) {
      // Not worth blocking the start forever, sending still works. The LED keeps showing it.
      for (int i = 0; i < 3; i++) {
        if (dio1Works()) return true;
        board.blinkFault(4);
      }
      board.setDio1Fault();
      return true;
    }

    Serial.println("Core1262: RadioLib could not start it, error number see above. Trying again...");
    board.blinkFault(3);
  }
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);   // create new random identity
}
