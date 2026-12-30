// Self-levelling for roll and pitch. The angle loop picks a turn rate and the
// rate loop drives the motors to match it.

#pragma once

#include "pid.h"
#include "mixer.h"
#include "motors.h"
#include "complementary_filter.h"

class FlightController {
 public:
  FlightController()

      // angle loop: deg in, deg/s out
      : angle_roll_pid_(4.0f, 0.0f, 0.0f, 90.0f),
        angle_pitch_pid_(4.0f, 0.0f, 0.0f, 90.0f),

        // rate loop: deg/s in, throttle out
        rate_roll_pid_(0.010f, 0.0f, 0.0002f, 0.25f),
        rate_pitch_pid_(0.010f, 0.0f, 0.0002f, 0.25f) {}

  void setSelfLevel(bool enable, float base_throttle = 0.0f) {
    self_level_active_ = enable;
    base_throttle_ = constrain(base_throttle, 0.0f, 1.0f);
    angle_roll_pid_.reset();
    angle_pitch_pid_.reset();
    rate_roll_pid_.reset();
    rate_pitch_pid_.reset();
  }

  bool selfLevelActive() const {
    return self_level_active_;
  }

  void update(ComplementaryFilter &filter, float gyro_x_dps, float gyro_y_dps,
              float dt, Motors &motors,
              float target_roll_deg = 0.0f, float target_pitch_deg = 0.0f) {
    if (!self_level_active_) {
      return;
    }

    float roll_angle_error = target_roll_deg - filter.roll_deg;
    float pitch_angle_error = target_pitch_deg - filter.pitch_deg;

    float target_roll_rate = angle_roll_pid_.update(roll_angle_error, dt);
    float target_pitch_rate = angle_pitch_pid_.update(pitch_angle_error, dt);

    float roll_rate_error = target_roll_rate - gyro_x_dps;
    float pitch_rate_error = target_pitch_rate - gyro_y_dps;

    float roll_correction = rate_roll_pid_.update(roll_rate_error, dt);
    float pitch_correction = rate_pitch_pid_.update(pitch_rate_error, dt);

    last_throttles_ = mixMotors(base_throttle_, roll_correction, pitch_correction);

    motors.setThrottle(0, last_throttles_.mot1);
    motors.setThrottle(1, last_throttles_.mot2);
    motors.setThrottle(2, last_throttles_.mot3);
    motors.setThrottle(3, last_throttles_.mot4);
  }

  const MotorThrottles &lastThrottles() const {
    return last_throttles_;
  }

 private:
  PID angle_roll_pid_;
  PID angle_pitch_pid_;
  PID rate_roll_pid_;
  PID rate_pitch_pid_;

  bool self_level_active_ = false;
  float base_throttle_ = 0.0f;
  MotorThrottles last_throttles_ = {0.0f, 0.0f, 0.0f, 0.0f};
};
