// Reads the battery. The 100k/100k divider halves the voltage so the ADC can take it.

#pragma once

#include <Arduino.h>
#include "../common/pins.h"

class BatteryMonitor {
 public:
  void begin() {
    analogReadResolution(12);
    analogSetPinAttenuation(PIN_ADC_BAT, ADC_11db);
  }

  // Single reads were too noisy with this divider, so I average 64.
  float readDividerVolts() {
    uint32_t sum = 0;
    for (int i = 0; i < OVERSAMPLE_COUNT; i++) {
      sum += analogRead(PIN_ADC_BAT);
    }
    float avg_counts = sum / (float)OVERSAMPLE_COUNT;
    return avg_counts * (ADC_REF_VOLTS / ADC_MAX_COUNTS);
  }

  float readBatteryVolts() {
    return readDividerVolts() * divider_ratio_;
  }

  // Pass in a multimeter reading to correct for the resistors.
  float calibrate(float true_battery_volts) {
    float measured = readDividerVolts();
    divider_ratio_ = true_battery_volts / measured;
    return divider_ratio_;
  }

  static constexpr float FULL_VOLTS = 4.2f;
  static constexpr float MIN_SAFE_VOLTS = 3.3f;

 private:
  static const int OVERSAMPLE_COUNT = 64;
  static constexpr float ADC_REF_VOLTS = 3.3f;
  static constexpr float ADC_MAX_COUNTS = 4095.0f;
  float divider_ratio_ = 2.0f;
};
