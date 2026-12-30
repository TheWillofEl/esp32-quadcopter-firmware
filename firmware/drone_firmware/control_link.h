// Commands over UDP, like arm=1,thr=35,roll=0,pitch=0
// Any packet resets the failsafe.

#pragma once

#include <Arduino.h>
#include <WiFiUdp.h>
#include "motors.h"
#include "flight_controller.h"

class ControlLink {
 public:
  bool poll(WiFiUDP &udp, Motors &motors, FlightController &flight) {
    int packet_size = udp.parsePacket();
    if (packet_size <= 0) {
      return false;
    }

    last_sender_ip_ = udp.remoteIP();
    have_sender_ip_ = true;

    char buf[96];
    int len = udp.read(buf, sizeof(buf) - 1);
    if (len <= 0) {
      return false;
    }
    buf[len] = '\0';

    motors.feedFailsafe();

    bool want_arm = false;
    bool have_arm_field = false;
    float throttle_pct = last_throttle_pct_;
    float target_roll = 0.0f;
    float target_pitch = 0.0f;
    bool have_setpoint = false;

    char *saveptr = nullptr;
    char *token = strtok_r(buf, ",", &saveptr);
    while (token != nullptr) {
      char *eq = strchr(token, '=');
      if (eq != nullptr) {
        *eq = '\0';
        const char *key = token;
        const char *value = eq + 1;
        if (strcmp(key, "arm") == 0) {
          want_arm = (atoi(value) != 0);
          have_arm_field = true;
        } else if (strcmp(key, "thr") == 0) {
          throttle_pct = constrain((float)atof(value), 0.0f, 100.0f);
        } else if (strcmp(key, "roll") == 0) {
          target_roll = (float)atof(value);
          have_setpoint = true;
        } else if (strcmp(key, "pitch") == 0) {
          target_pitch = (float)atof(value);
          have_setpoint = true;
        }
      }
      token = strtok_r(nullptr, ",", &saveptr);
    }

    if (have_arm_field) {
      if (want_arm) {
        motors.arm();
        flight.setSelfLevel(true, throttle_pct / 100.0f);
      } else {
        motors.disarm();
        flight.setSelfLevel(false);

        // so the next arm doesn't start at the old throttle
        throttle_pct = 0.0f;
        last_target_roll_ = 0.0f;
        last_target_pitch_ = 0.0f;
      }
    } else if (motors.isArmed()) {
      flight.setSelfLevel(true, throttle_pct / 100.0f);
    }

    last_throttle_pct_ = throttle_pct;
    last_target_roll_ = have_setpoint ? target_roll : last_target_roll_;
    last_target_pitch_ = have_setpoint ? target_pitch : last_target_pitch_;

    return true;
  }

  float targetRollDeg() const { return last_target_roll_; }
  float targetPitchDeg() const { return last_target_pitch_; }

  bool haveSenderIP() const { return have_sender_ip_; }
  IPAddress senderIP() const { return last_sender_ip_; }

 private:
  float last_throttle_pct_ = 0.0f;
  float last_target_roll_ = 0.0f;
  float last_target_pitch_ = 0.0f;
  IPAddress last_sender_ip_;
  bool have_sender_ip_ = false;
};
