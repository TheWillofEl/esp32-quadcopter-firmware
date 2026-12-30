// MPU-6050 driver, reads on interrupt.

#pragma once

#include <Wire.h>
#include "../common/pins.h"

// flip to -1 if an axis is backwards
#define GYRO_X_SIGN 1
#define GYRO_Y_SIGN 1
#define GYRO_Z_SIGN 1
#define ACCEL_X_SIGN 1
#define ACCEL_Y_SIGN 1
#define ACCEL_Z_SIGN 1

class MPU6050 {
 public:
  float accel_x_g, accel_y_g, accel_z_g;
  float gyro_x_dps, gyro_y_dps, gyro_z_dps;

  static volatile bool data_ready;

  bool begin() {
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);

    uint8_t who_am_i = readRegister(REG_WHO_AM_I);
    if (who_am_i != I2C_ADDRESS) {
      return false;
    }

    // wake up
    writeRegister(REG_PWR_MGMT_1, 0x00);
    delay(100);

    // +-500 deg/s
    writeRegister(REG_GYRO_CONFIG, 0x08);

    // +-4 g
    writeRegister(REG_ACCEL_CONFIG, 0x08);

    // ~42 Hz low-pass, cuts motor vibration
    writeRegister(REG_CONFIG, 0x03);

    // interrupt when data is ready
    writeRegister(REG_INT_ENABLE, 0x01);

    pinMode(PIN_MPU_INT, INPUT);

    return true;
  }

  bool readIfReady() {
    if (!data_ready) {
      return false;
    }
    data_ready = false;

    uint8_t buf[14];
    readRegisters(REG_ACCEL_XOUT_H, buf, 14);

    int16_t raw_accel_x = (buf[0] << 8) | buf[1];
    int16_t raw_accel_y = (buf[2] << 8) | buf[3];
    int16_t raw_accel_z = (buf[4] << 8) | buf[5];

    int16_t raw_gyro_x = (buf[8] << 8) | buf[9];
    int16_t raw_gyro_y = (buf[10] << 8) | buf[11];
    int16_t raw_gyro_z = (buf[12] << 8) | buf[13];

    accel_x_g = ACCEL_X_SIGN * raw_accel_x / 8192.0f;
    accel_y_g = ACCEL_Y_SIGN * raw_accel_y / 8192.0f;
    accel_z_g = ACCEL_Z_SIGN * raw_accel_z / 8192.0f;
    gyro_x_dps = GYRO_X_SIGN * raw_gyro_x / 65.5f;
    gyro_y_dps = GYRO_Y_SIGN * raw_gyro_y / 65.5f;
    gyro_z_dps = GYRO_Z_SIGN * raw_gyro_z / 65.5f;

    return true;
  }

  static void IRAM_ATTR onInterrupt() {
    data_ready = true;
  }

 private:
  static const uint8_t I2C_ADDRESS = 0x68;
  static const uint8_t REG_WHO_AM_I = 0x75;
  static const uint8_t REG_PWR_MGMT_1 = 0x6B;
  static const uint8_t REG_GYRO_CONFIG = 0x1B;
  static const uint8_t REG_ACCEL_CONFIG = 0x1C;
  static const uint8_t REG_CONFIG = 0x1A;
  static const uint8_t REG_INT_ENABLE = 0x38;
  static const uint8_t REG_ACCEL_XOUT_H = 0x3B;

  void writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(I2C_ADDRESS);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
  }

  uint8_t readRegister(uint8_t reg) {
    uint8_t value;
    readRegisters(reg, &value, 1);
    return value;
  }

  void readRegisters(uint8_t start_reg, uint8_t *buf, uint8_t count) {
    Wire.beginTransmission(I2C_ADDRESS);
    Wire.write(start_reg);
    Wire.endTransmission(false);
    Wire.requestFrom(I2C_ADDRESS, count);
    for (uint8_t i = 0; i < count && Wire.available(); i++) {
      buf[i] = Wire.read();
    }
  }
};

volatile bool MPU6050::data_ready = false;
