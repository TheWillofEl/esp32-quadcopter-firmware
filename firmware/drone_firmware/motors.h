// Brushed motors, one MOSFET each. 20 kHz PWM so they don't whine.

#pragma once

#include <Arduino.h>
#include "../common/pins.h"

class Motors {
 public:
  // capped while I'm still testing
  static constexpr float MAX_THROTTLE_DURING_DEVELOPMENT = 0.35f;

  static constexpr uint32_t FAILSAFE_TIMEOUT_MILLIS = 500;

  void begin() {
    ledcAttach(PIN_MOT_1, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
    ledcAttach(PIN_MOT_2, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
    ledcAttach(PIN_MOT_3, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
    ledcAttach(PIN_MOT_4, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);

    stopAll();
  }

  void arm() {
    armed_ = true;
    last_command_millis_ = millis();
  }

  void disarm() {
    armed_ = false;
    stopAll();
  }

  bool isArmed() const {
    return armed_;
  }

  void feedFailsafe() {
    last_command_millis_ = millis();
  }

  // disarm if commands stop
  bool checkFailsafe() {
    if (!armed_) {
      return false;
    }
    if (millis() - last_command_millis_ > FAILSAFE_TIMEOUT_MILLIS) {
      disarm();
      return true;
    }
    return false;
  }

  // 0 V means the sense line is broken, so that disarms too
  bool checkBatteryCutoff(float battery_volts) {
    if (battery_volts < MIN_SAFE_BATTERY_VOLTS) {
      disarm();
      return true;
    }
    return false;
  }

  void setThrottle(int motor_index, float throttle) {
    if (!armed_) {
      throttle = 0.0f;
    }
    throttle = constrain(throttle, 0.0f, MAX_THROTTLE_DURING_DEVELOPMENT);

    uint32_t duty = (uint32_t)(throttle * PWM_MAX_DUTY);
    ledcWrite(pinForMotor(motor_index), duty);
  }

  void stopAll() {
    ledcWrite(PIN_MOT_1, 0);
    ledcWrite(PIN_MOT_2, 0);
    ledcWrite(PIN_MOT_3, 0);
    ledcWrite(PIN_MOT_4, 0);
  }

 private:
  static const int PWM_FREQ_HZ = 20000;
  static const int PWM_RESOLUTION_BITS = 10;
  static const uint32_t PWM_MAX_DUTY = (1 << PWM_RESOLUTION_BITS) - 1;

  static constexpr float MIN_SAFE_BATTERY_VOLTS = 3.3f;

  bool armed_ = false;
  uint32_t last_command_millis_ = 0;

  int pinForMotor(int motor_index) {
    switch (motor_index) {
      case 0: return PIN_MOT_1;
      case 1: return PIN_MOT_2;
      case 2: return PIN_MOT_3;
      case 3: return PIN_MOT_4;
      default: return PIN_MOT_1;
    }
  }
};
