// First test on a new board: blink the LEDs, print over USB.

#include "../common/pins.h"

const int LED_PINS[] = {PIN_LED_RED, PIN_LED_GREEN, PIN_LED_BLUE};
const char *LED_NAMES[] = {"RED", "GREEN", "BLUE"};
const int NUM_LEDS = 3;

void setup() {
  Serial.begin(115200);

  delay(500);

  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  Serial.println();
  Serial.println("=== drone-firmware: hello_board ===");
  Serial.println("If you can read this, UART + auto-reset are working.");
  Serial.printf("Chip: %s, %d MHz, %d cores\n", ESP.getChipModel(),
                ESP.getCpuFreqMHz(), ESP.getChipCores());
  Serial.printf("Flash size: %u bytes\n", ESP.getFlashChipSize());
}

void loop() {
  static int heartbeat = 0;

  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    Serial.printf("[%d] LED %s ON\n", heartbeat, LED_NAMES[i]);
    delay(300);
    digitalWrite(LED_PINS[i], LOW);
  }

  heartbeat++;
  delay(700);
}
