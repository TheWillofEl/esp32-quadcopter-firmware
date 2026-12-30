// Main flight code.

#include "../common/pins.h"
#include "mpu6050.h"
#include "battery.h"
#include "complementary_filter.h"
#include "telemetry.h"
#include "motors.h"
#include "flight_controller.h"
#include "control_link.h"
#include "serial_console.h"

MPU6050 imu;
BatteryMonitor battery;
ComplementaryFilter filter;
Telemetry telemetry;
Motors motors;
FlightController flight;
ControlLink control_link;
SerialConsole console;

uint32_t last_update_micros = 0;
float last_dt_ = 0.0f;

uint32_t loop_count = 0;
uint32_t hz_window_start_millis = 0;
uint32_t measured_loop_hz = 0;

const uint32_t TELEMETRY_INTERVAL_MILLIS = 50;
uint32_t last_telemetry_millis = 0;

void onMpuInterrupt() {
  MPU6050::onInterrupt();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("=== drone-firmware: Phase 5 (Wi-Fi control link) ===");

  if (!imu.begin()) {
    Serial.println("FATAL: MPU-6050 WHO_AM_I check failed. Halting.");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("MPU-6050 initialized (WHO_AM_I OK).");

  attachInterrupt(digitalPinToInterrupt(PIN_MPU_INT), onMpuInterrupt, RISING);

  battery.begin();

  // need one reading before the filter can start
  while (!imu.readIfReady()) {
    delay(1);
  }
  filter.init(imu.accel_x_g, imu.accel_y_g, imu.accel_z_g);

  telemetry.begin();

  motors.begin();
  console.begin();

  last_update_micros = micros();
  hz_window_start_millis = millis();

  Serial.println("Setup complete. Streaming telemetry over Wi-Fi AP.");
}

void loop() {
  bool imu_updated = imu.readIfReady();
  if (imu_updated) {
    uint32_t now_micros = micros();
    float dt = (now_micros - last_update_micros) / 1000000.0f;
    last_update_micros = now_micros;
    last_dt_ = dt;

    filter.update(imu.gyro_x_dps, imu.gyro_y_dps,
                   imu.accel_x_g, imu.accel_y_g, imu.accel_z_g, dt);
  }

  // USB still works if Wi-Fi drops
  console.poll(motors, battery, filter, flight);

  if (control_link.poll(telemetry.udp(), motors, flight)) {
    if (control_link.haveSenderIP()) {
      telemetry.setGroundStation(control_link.senderIP());
    }
  }

  if (imu_updated) {
    flight.update(filter, imu.gyro_x_dps, imu.gyro_y_dps, last_dt_, motors,
                   control_link.targetRollDeg(), control_link.targetPitchDeg());
  }

  // safety checks, every loop
  float battery_volts = battery.readBatteryVolts();
  if (motors.checkFailsafe()) {
    flight.setSelfLevel(false);
    Serial.println("FAILSAFE: no command received in time. Motors disarmed.");
  }
  if (motors.checkBatteryCutoff(battery_volts)) {
    flight.setSelfLevel(false);
    Serial.println("BATTERY CUTOFF: voltage below safe minimum. Motors disarmed.");
  }

  loop_count++;
  uint32_t now_millis = millis();
  if (now_millis - hz_window_start_millis >= 1000) {
    measured_loop_hz = loop_count;
    loop_count = 0;
    hz_window_start_millis = now_millis;
  }

  if (now_millis - last_telemetry_millis >= TELEMETRY_INTERVAL_MILLIS) {
    last_telemetry_millis = now_millis;
    telemetry.send(filter.roll_deg, filter.pitch_deg, battery_volts,
                    measured_loop_hz);
  }
}
