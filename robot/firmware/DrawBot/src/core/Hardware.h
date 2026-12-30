#pragma once
// The only things the behavior code knows about hardware. To change a part,
// write a new class for one of these and change one line in DrawBot.ino.
#include <stdint.h>

namespace drawbot {

struct Rgb {
  float r, g, b;
};

class ColorSensor {
 public:
  virtual ~ColorSensor() {}
  virtual bool begin() = 0;
  // Returns true and fills `out` only when there is a new, valid reading.
  virtual bool read(Rgb& out) = 0;
};

class DistanceSensor {
 public:
  static const uint16_t kNothingInRange = 0xFFFF;
  virtual ~DistanceSensor() {}
  virtual bool begin() = 0;
  // Returns true and fills `mm` only when there is a new, valid reading.
  // "Nothing in range" is a valid reading; a broken sensor is not.
  virtual bool read(uint16_t& mm) = 0;
};

class DriveTrain {
 public:
  virtual ~DriveTrain() {}
  virtual bool begin() = 0;
  // Each side from -1 (full reverse) to 1 (full forward).
  virtual void drive(float left, float right) = 0;
  virtual void stop() = 0;
};

}  // namespace drawbot
