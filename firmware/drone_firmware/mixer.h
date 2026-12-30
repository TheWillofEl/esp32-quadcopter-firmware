// Splits throttle and corrections across the four motors (X layout).

#pragma once

#include <Arduino.h>

struct MotorThrottles {
  float mot1;  // rear left
  float mot2;  // front left
  float mot3;  // front right
  float mot4;  // rear right
};

inline MotorThrottles mixMotors(float base_throttle, float roll_correction,
                                 float pitch_correction,
                                 float yaw_correction = 0.0f) {
  MotorThrottles t;
  t.mot1 = base_throttle + roll_correction + pitch_correction + yaw_correction;
  t.mot2 = base_throttle + roll_correction - pitch_correction - yaw_correction;
  t.mot3 = base_throttle - roll_correction - pitch_correction + yaw_correction;
  t.mot4 = base_throttle - roll_correction + pitch_correction - yaw_correction;

  t.mot1 = constrain(t.mot1, 0.0f, 1.0f);
  t.mot2 = constrain(t.mot2, 0.0f, 1.0f);
  t.mot3 = constrain(t.mot3, 0.0f, 1.0f);
  t.mot4 = constrain(t.mot4, 0.0f, 1.0f);
  return t;
}
