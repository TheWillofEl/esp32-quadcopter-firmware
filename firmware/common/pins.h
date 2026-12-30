// Pins for my quadcopter board (ESP32-S3-WROOM-1-N8).

#pragma once

// Motors
#define PIN_MOT_1 6  // rear left, CCW
#define PIN_MOT_2 4  // front left, CW
#define PIN_MOT_3 3  // front right, CCW
#define PIN_MOT_4 5  // rear right, CW

// LEDs
#define PIN_LED_RED   8
#define PIN_LED_GREEN 9
#define PIN_LED_BLUE  7

// MPU-6050
#define PIN_SDA      10
#define PIN_SCL      11
#define PIN_MPU_INT  12

// Battery voltage (halved)
#define PIN_ADC_BAT  2

// Boot button
#define PIN_IO0  0

// J5 expansion header
#define PIN_IO15 15
#define PIN_IO16 16
#define PIN_IO17 17
#define PIN_IO18 18

// J6 (SPI) and J4 (second I2C bus)
#define PIN_SPI_MOSI 35
#define PIN_SPI_CLK  36
#define PIN_SPI_MISO 37
#define PIN_SPI_CS   42
#define PIN_SDA1     40
#define PIN_SCL1     41
