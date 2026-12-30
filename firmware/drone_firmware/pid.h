// PID, used for both the angle and rate loops.

#pragma once

#include <Arduino.h>
#include <math.h>

class PID {
 public:
  PID(float kp, float ki, float kd, float output_limit)
      : kp_(kp), ki_(ki), kd_(kd), output_limit_(output_limit) {}

  void reset() {
    integral_ = 0.0f;
    prev_error_ = 0.0f;
    has_prev_error_ = false;
  }

  float update(float error, float dt) {
    if (dt <= 0.0f) {
      return constrain(kp_ * error, -output_limit_, output_limit_);
    }

    integral_ += error * dt;

    if (ki_ != 0.0f) {
      // stop windup
      float integral_limit = fabsf(output_limit_ / ki_);
      integral_ = constrain(integral_, -integral_limit, integral_limit);
    }

    float derivative = 0.0f;
    if (has_prev_error_) {
      derivative = (error - prev_error_) / dt;
    }
    prev_error_ = error;
    has_prev_error_ = true;

    float output = kp_ * error + ki_ * integral_ + kd_ * derivative;
    return constrain(output, -output_limit_, output_limit_);
  }

 private:
  float kp_;
  float ki_;
  float kd_;
  float output_limit_;

  float integral_ = 0.0f;
  float prev_error_ = 0.0f;
  bool has_prev_error_ = false;
};
