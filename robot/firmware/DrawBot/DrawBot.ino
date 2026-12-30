// DrawBot: follows a marker line, stops for obstacles.
// Written for the recommended parts (ESP32, TCS34725, VL53L0X, FS90R servos),
// which are not confirmed yet. To change a part, swap its class below; nothing
// in src/core needs to change.
#include <Arduino.h>

#include "Settings.h"
#include "src/core/Messages.h"
#include "src/core/Robot.h"
#include "src/esp32/ServoGrabber.h"
#include "src/esp32/ServoWheels.h"
#include "src/esp32/Tcs34725Color.h"
#include "src/esp32/Vl53l0xDistance.h"
#include "src/esp32/WifiLink.h"

drawbot::Config config;
Tcs34725Color colorSensor;
Vl53l0xDistance distanceSensor;
ServoWheels wheels;
drawbot::Robot robot(config, colorSensor, distanceSensor, wheels);
drawbot::Messages messages(robot);
WifiLink wifi(messages);
// ServoGrabber grabber;       // attachment, line 1 of 2

// The same messages also work over USB, one per line, for testing at a desk.
// USB has no "page went silent" stop, so keep a hand near the robot.
void readUsb() {
  static char line[128];
  static size_t length = 0;
  while (Serial.available()) {
    const char c = Serial.read();
    if (c != '\n') {
      if (length < sizeof line) line[length++] = c;
      continue;
    }
    if (length < sizeof line) {  // a line that is too long is dropped
      line[length] = 0;
      messages.receive(line, false, millis());
    }
    length = 0;
  }
}

void printStatus() {
  static uint32_t printedAt = 0;
  if (millis() - printedAt < 500) return;
  printedAt = millis();
  char text[384];
  messages.writeStatus(text, sizeof text);
  Serial.println(text);
}

void setup() {
  Serial.begin(115200);
  // robot.attach(grabber);    // attachment, line 2 of 2
  robot.begin(millis());       // stays still until it receives "start"
  if (!wifi.begin(kWifiName, kWifiPassword)) Serial.println("Wi-Fi did not start");
}

void loop() {
  readUsb();
  wifi.update(millis());
  messages.update(millis());
  robot.update(millis());
  printStatus();
}
