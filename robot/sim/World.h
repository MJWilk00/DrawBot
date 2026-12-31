#pragma once
// A flat sheet of paper with marker strokes, solid objects, and a simulated
// robot. It plugs into the same three interfaces as the real hardware.
#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

#include "../firmware/DrawBot/src/core/Hardware.h"

namespace sim {

struct Point { double x, y; };

struct Stroke {
  std::vector<Point> points;
  double widthMm;
  drawbot::Rgb reflect;  // share of light the ink sends back
  std::string css;
};

struct Disc {            // a solid object, or another robot when it moves
  double x, y, radius;
  double vx, vy;
};

// The robot, in millimetres. Sizes follow chassis version 1, not yet printed;
// speeds, noise and delays are GUESSES.
struct Body {
  double wheelbase = 107;
  double sensorAhead = 36;     // color sensor, ahead of the axle
  double sensorSide = 11;      // and right of the center line (negative: left)
  double frontAhead = 55;      // front of the robot, where distance is measured
  double topSpeed = 250;       // 80 rpm with 60 mm wheels
  double spotRadius = 4;       // paper area the color sensor sees
  double leftGain = 1.04;      // servos never match exactly
  double rightGain = 0.96;
  double servoLagS = 0.06;
  double colorNoise = 0.02;
  double distanceNoiseMm = 4;
  double coneDeg = 12.5;       // half of the distance sensor's 25 degree view
};

class World : public drawbot::ColorSensor, public drawbot::DistanceSensor, public drawbot::DriveTrain {
 public:
  explicit World(unsigned seed = 1) : rng_(seed) {}

  std::vector<Stroke> strokes;
  std::vector<Disc> discs;
  Body body;
  double x = 0, y = 0, heading = 0;  // axle centre; heading in radians
  bool colorWorks = true, distanceWorks = true;

  void step(double dt);              // move time forward
  uint32_t nowMs() const { return uint32_t(time_ * 1000 + 0.5); }
  Point sensor() const { return at(body.sensorAhead, body.sensorSide); }
  double gapTo(const Disc& d) const; // robot front to surface
  double sideOf(const Disc& d) const;  // how far right of the robot's middle
  double speed() const { return (vl_ + vr_) / 2; }
  bool wheelsStill() const { return std::abs(vl_) < 1 && std::abs(vr_) < 1; }

  bool begin() override { return true; }
  bool read(drawbot::Rgb& out) override;
  bool read(uint16_t& mm) override;
  void drive(float left, float right) override { cl_ = clamp(left); cr_ = clamp(right); }
  void stop() override { cl_ = cr_ = 0; }

 private:
  static double clamp(double v) { return v > 1 ? 1 : v < -1 ? -1 : v; }
  Point at(double ahead, double right) const;
  double noise(double sd) { return std::normal_distribution<double>(0, sd)(rng_); }
  std::mt19937 rng_;
  double time_ = 0, cl_ = 0, cr_ = 0, vl_ = 0, vr_ = 0;
  double colorAt_ = 0, distanceAt_ = 0;
};

double distanceToStroke(const Stroke& s, Point p);

// Tracks
Stroke marker(std::vector<Point> pts, double width, const std::string& color);
std::vector<Point> smooth(const std::vector<Point>& corners, bool closed);

}  // namespace sim
