#include "PhoneNodeBoard.h"

#include <InternalFileSystem.h>
#include <bluefruit.h>
#include <MyMesh.h>     // companion or repeater, depending on the include path in platformio.ini

extern MyMesh the_mesh;

static const char* FIRST_START_FILE = "/phone_node";

void PhoneNodeBoard::begin() {
  NRF52Board::begin();

  pinMode(PIN_LED, OUTPUT);
  setLed(true);

  // The Core1262 hangs on the switched 3.3 V output of the ProMicro.
  // The 100 uF capacitor on the PCB needs a moment to charge.
  pinMode(PIN_VCC_EN, OUTPUT);
  digitalWrite(PIN_VCC_EN, HIGH);
  delay(50);
}

void PhoneNodeBoard::onBootComplete() {
  // At 869.4 - 869.65 MHz the EU allows 500 mW, but only 10 % of the time.
  // MeshCore starts with 50 % (factor 1), factor 9 means 10 %.
  // Only done once: after that the value belongs to the user ("set dutycycle ..."), even after a restart.
  if (InternalFS.exists(FIRST_START_FILE)) return;

  the_mesh.getNodePrefs()->airtime_factor = 9.0f;
  the_mesh.savePrefs();

  Adafruit_LittleFS_Namespace::File file(InternalFS);
  if (file.open(FIRST_START_FILE, Adafruit_LittleFS_Namespace::FILE_O_WRITE)) {
    file.write('1');
    file.close();
  }
}

void PhoneNodeBoard::loop() {
  if (_transmitting) return;    // LED stays on until the packet is out

  uint32_t now = millis();
  if (_dio1_fault) {            // four flashes, then one second off
    setLed((now % 2000) < 1000 && (now % 250) < 100);
    return;
  }
  setLed(isAppConnected() ? (now % 4000) < 20 : (now % 1000) < 100);
}

bool PhoneNodeBoard::isAppConnected() {
#if defined(BLE_PIN_CODE)
  return Bluefruit.connected() > 0;
#elif defined(ENABLE_USB_INTERFACE)
  return (bool) Serial;         // true while an app has the USB port open
#else
  return true;                  // the repeater does not wait for an app
#endif
}

void PhoneNodeBoard::onBeforeTransmit() {
  _transmitting = true;
  setLed(true);
}

void PhoneNodeBoard::onAfterTransmit() {
  _transmitting = false;
  setLed(false);
}

void PhoneNodeBoard::blinkFault(int flashes) {
  for (int i = 0; i < 4; i++) {
    for (int flash = 0; flash < flashes; flash++) {
      setLed(true);
      delay(100);
      setLed(false);
      delay(150);
    }
    delay(750);
  }
  setLed(true);
}

void PhoneNodeBoard::setLed(bool on) {
  digitalWrite(PIN_LED, on ? LED_STATE_ON : !LED_STATE_ON);
}
