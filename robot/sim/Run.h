#pragma once
#include <functional>
#include <vector>

#include "../firmware/DrawBot/src/core/Robot.h"
#include "World.h"

namespace sim {

// The real robot code driving the simulated robot, plus a record of the trip.
struct Run {
  // Even seeds put the color sensor in the left slot, odd seeds in the right.
  explicit Run(unsigned seed = 1) : world(seed), robot(config, world, world, world) {
    if (seed % 2 == 0) world.body.sensorSide = -world.body.sensorSide;
    config.sensorOnLeft = world.body.sensorSide < 0;
  }

  drawbot::Config config;
  World world;
  drawbot::Robot robot;
  std::vector<Point> trail;                     // color sensor path
  std::vector<drawbot::RobotState> stateAt;     // one per trail point

  void placeAt(double x, double y, double heading) {  // puts the SENSOR at x, y
    world.heading = heading;
    world.x = world.y = 0;
    const Point s = world.sensor();
    world.x = x - s.x;
    world.y = y - s.y;
  }
  // Learns paper on a blank patch, picks the color, and lets readings settle.
  void prepare(drawbot::ColorName color) {
    robot.begin(world.nowMs());
    std::vector<Stroke> keep;
    keep.swap(world.strokes);
    advance(0.1);
    robot.learnPaper();
    keep.swap(world.strokes);
    robot.selectColor(color);
    advance(0.1);
  }
  void advance(double seconds, const std::function<void()>& each = nullptr) {
    const double dt = 0.005;
    for (int i = 0, n = int(seconds / dt); i < n; i++) {
      world.step(dt);
      robot.update(world.nowMs());
      if (i % 4 == 0) {
        trail.push_back(world.sensor());
        stateAt.push_back(robot.state());
      }
      if (each) each();
    }
  }
  // Share of the stroke's length that the sensor passed within `mm` of.
  double covered(const Stroke& s, double mm = 15) const {
    int hit = 0;
    for (const Point& p : s.points) {
      for (const Point& t : trail) {
        if (std::hypot(p.x - t.x, p.y - t.y) <= mm) { hit++; break; }
      }
    }
    return double(hit) / s.points.size();
  }
};

inline std::vector<Point> doodle() {  // a wobbly closed loop, about 2.4 m long
  return smooth({{150, 300}, {200, 150}, {360, 110}, {470, 190}, {600, 120}, {760, 150},
                 {820, 300}, {740, 430}, {590, 400}, {480, 480}, {330, 450}, {220, 470}}, true);
}

}  // namespace sim
