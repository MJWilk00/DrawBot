#pragma once
#include <Wire.h>
#define TCS34725_ADDRESS (0x29)
#define TCS34725_INTEGRATIONTIME_24MS (0xF6)
typedef enum { TCS34725_GAIN_4X = 0x01 } tcs34725Gain_t;
struct Adafruit_TCS34725 {
  Adafruit_TCS34725(uint8_t, tcs34725Gain_t);
  boolean begin(uint8_t addr = TCS34725_ADDRESS, TwoWire* theWire = &Wire);
  void getRawData(uint16_t* r, uint16_t* g, uint16_t* b, uint16_t* c);
};
