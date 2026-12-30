ESP32-S3 QUADCOPTER

A Wi-Fi drone built from a single circuit board. The board holds all the
electronics and is also the frame. I designed it in Altium and wrote the
firmware in C++ with the Arduino IDE.


HARDWARE

Microcontroller   ESP32-S3-WROOM-1-N8
Motion sensor     MPU-6050
Motors            4 brushed motors, one MOSFET each
Battery           1-cell LiPo, 450 mAh, 25C
Charging          USB-C, MCP73871
Programming       USB-C, CP2102N with auto reset
Board             4 layers


FIRMWARE

- Reads the motion sensor and works out roll and pitch
- Levels itself with two PID loops, one for angle and one for turn rate
- Makes its own Wi-Fi network for control and live data
- Motors only spin once it is armed
- Motors stop if the signal drops for half a second or the battery gets low

It only controls roll and pitch. There is no yaw or altitude hold.


FILES

firmware/drone_firmware   the flight code
firmware/hello_board      LED and USB test for a new board
firmware/common           pin numbers
hardware/schematics       schematics
hardware/pcb              3D views and the four copper layers
hardware/photos           the real drone
hardware/BOM.csv          parts list


UPLOADING

Open firmware/drone_firmware/drone_firmware.ino in the Arduino IDE, pick
"ESP32S3 Dev Module" and upload over USB-C. Keep the firmware folders
together, since the code uses common/pins.h.

Take the propellers off before testing the motors.


Ahmed El Shatoury
