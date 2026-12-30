// The drone makes its own Wi-Fi network and sends data over UDP.

#pragma once

#include <WiFi.h>
#include <WiFiUdp.h>

class Telemetry {
 public:
  // change before flying
  static constexpr const char *AP_SSID = "drone-firmware";
  static constexpr const char *AP_PASSWORD = "flyme1234";
  static const uint16_t TELEMETRY_PORT = 4210;

  void begin() {
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    IPAddress ip = WiFi.softAPIP();
    Serial.printf("Wi-Fi AP started. SSID: %s  IP: %s\n", AP_SSID,
                   ip.toString().c_str());
    udp_.begin(TELEMETRY_PORT);
  }

  void send(float roll_deg, float pitch_deg, float battery_volts,
            uint32_t loop_hz) {
    checkForGroundStation();

    char msg[96];
    int len = snprintf(msg, sizeof(msg), "roll=%.2f,pitch=%.2f,batt=%.2f,hz=%lu",
                        roll_deg, pitch_deg, battery_volts,
                        (unsigned long)loop_hz);

    IPAddress dest = has_ground_station_ ? ground_station_ip_
                                          : IPAddress(255, 255, 255, 255);
    udp_.beginPacket(dest, TELEMETRY_PORT);
    udp_.write((const uint8_t *)msg, len);
    udp_.endPacket();
  }

  // commands use the same socket
  WiFiUDP &udp() { return udp_; }

  void setGroundStation(IPAddress ip) {
    ground_station_ip_ = ip;
    has_ground_station_ = true;
  }

 private:
  WiFiUDP udp_;
  IPAddress ground_station_ip_;
  bool has_ground_station_ = false;

  void checkForGroundStation() {
    int packet_size = udp_.parsePacket();
    if (packet_size > 0) {
      ground_station_ip_ = udp_.remoteIP();
      has_ground_station_ = true;
      uint8_t discard[32];
      udp_.read(discard, sizeof(discard));
    }
  }
};
