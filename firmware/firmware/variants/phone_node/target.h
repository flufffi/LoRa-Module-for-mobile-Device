#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/ArduinoHelpers.h>
#include <helpers/SensorManager.h>
#include "PhoneNodeBoard.h"

extern PhoneNodeBoard board;
extern WRAPPER_CLASS radio_driver;
extern VolatileRTCClock rtc_clock;    // no clock chip on the PCB, the app sets the time
extern SensorManager sensors;         // no sensors either

bool radio_init();
mesh::LocalIdentity radio_new_identity();
