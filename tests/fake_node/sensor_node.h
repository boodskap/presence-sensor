// Stands in for the shared sensor_node.h: settings, a battery, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

extern uint16_t fakeBatteryMv;
extern int32_t fakeHoldMin, fakeSensitivity;  // -1: as in config.h
#define LOG(...) do {} while (0)
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
inline int32_t setting(uint8_t code) {
  if (code == sensorlink::kHoldMin && fakeHoldMin >= 0) return fakeHoldMin;
  if (code == sensorlink::kSensitivity && fakeSensitivity >= 0) return fakeSensitivity;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
