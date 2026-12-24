#pragma once

#include <Arduino.h>
#include <MeshCore.h>
#include <helpers/NRF52Board.h>

/*
 * My LoRa Phone Node: ProMicro nRF52840 + Core1262-HF, powered by the phone over USB-C.
 * There is no display, no battery, no GPS and no button, so the blue LED is the only thing
 * that shows what is going on:
 *
 *   on                          starting up, or sending a LoRa packet
 *   one flash per second        waiting for the app to connect
 *   tiny flash every 4 s        app is connected
 *   three flashes, pause        the Core1262 does not answer, see radio_init() in target.cpp
 *   four flashes, pause         DIO1 is not connected: sending works, but nothing can be received
 */
class PhoneNodeBoard : public NRF52Board {
  bool _transmitting = false;
  bool _dio1_fault = false;

  void setLed(bool on);
  bool isAppConnected();

public:
  PhoneNodeBoard() : NRF52Board((char *) "PhoneNode_OTA") {}

  void begin() override;
  void onBootComplete() override;
  void loop() override;

  // MeshCore calls these around every LoRa transmission
  void onBeforeTransmit() override;
  void onAfterTransmit() override;

  uint16_t getBattMilliVolts() override { return 0; }   // no battery, 0 = "not supported" in MeshCore
  const char* getManufacturerName() const override { return "LoRa Phone Node"; }

  void blinkFault(int flashes);           // blocks for 6 to 7 seconds
  void setDio1Fault() { _dio1_fault = true; }
};
