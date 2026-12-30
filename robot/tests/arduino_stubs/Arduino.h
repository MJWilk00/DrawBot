#pragma once
// Just enough declarations to type-check the ESP32 files on a computer.
// Signatures follow arduino-esp32 3.x. This is NOT a full build.
#include <cstddef>
#include <cstdint>
#include <functional>
#define PROGMEM
typedef bool boolean;
uint32_t millis();
void delay(uint32_t);
bool ledcAttach(uint8_t pin, uint32_t freq, uint8_t resolution);
bool ledcWrite(uint8_t pin, uint32_t duty);
struct HardwareSerial {
  void begin(unsigned long);
  int available();
  int read();
  size_t println(const char*);
};
extern HardwareSerial Serial;
typedef void* QueueHandle_t;
typedef int BaseType_t;
#define pdTRUE 1
QueueHandle_t xQueueCreate(unsigned, unsigned);
BaseType_t xQueueReceive(QueueHandle_t, void*, uint32_t);
BaseType_t xQueueSend(QueueHandle_t, const void*, uint32_t);
