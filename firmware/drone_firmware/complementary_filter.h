// Roll and pitch. The gyro is fast but drifts, the accelerometer is noisy but
// doesn't, so I mix the two.

#pragma once

#include <math.h>

class ComplementaryFilter {
 public:
  float roll_deg = 0.0f;
  float pitch_deg = 0.0f;

  // alpha = how much I trust the gyro
  explicit ComplementaryFilter(float alpha = 0.98f) : alpha_(alpha) {}

  // start from the real angle, not zero
  void init(float accel_x_g, float accel_y_g, float accel_z_g) {
    roll_deg = accelRollDeg(accel_y_g, accel_z_g);
    pitch_deg = accelPitchDeg(accel_x_g, accel_y_g, accel_z_g);
  }

  void update(float gyro_x_dps, float gyro_y_dps,
              float accel_x_g, float accel_y_g, float accel_z_g,
              float dt) {
    float gyro_roll = roll_deg + gyro_x_dps * dt;
    float gyro_pitch = pitch_deg + gyro_y_dps * dt;

    float accel_roll = accelRollDeg(accel_y_g, accel_z_g);
    float accel_pitch = accelPitchDeg(accel_x_g, accel_y_g, accel_z_g);

    roll_deg = alpha_ * gyro_roll + (1.0f - alpha_) * accel_roll;
    pitch_deg = alpha_ * gyro_pitch + (1.0f - alpha_) * accel_pitch;
  }

 private:
  float alpha_;

  static float accelRollDeg(float ay, float az) {
    return atan2f(ay, az) * 180.0f / (float)M_PI;
  }

  static float accelPitchDeg(float ax, float ay, float az) {
    return atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / (float)M_PI;
  }
};
