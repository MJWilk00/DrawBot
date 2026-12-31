#include "World.h"

#include <algorithm>
#include <cmath>

namespace sim {

Point World::at(double ahead, double right) const {
  return {x + ahead * std::cos(heading) - right * std::sin(heading),
          y + ahead * std::sin(heading) + right * std::cos(heading)};
}

void World::step(double dt) {
  time_ += dt;
  const double k = 1 - std::exp(-dt / body.servoLagS);
  vl_ += (cl_ * body.topSpeed * body.leftGain - vl_) * k;
  vr_ += (cr_ * body.topSpeed * body.rightGain - vr_) * k;
  const double v = (vl_ + vr_) / 2;
  // y points down, as on a screen, so a positive heading change turns right.
  heading += (vl_ - vr_) / body.wheelbase * dt;
  x += v * std::cos(heading) * dt;
  y += v * std::sin(heading) * dt;
  for (Disc& d : discs) { d.x += d.vx * dt; d.y += d.vy * dt; }
}

double distanceToStroke(const Stroke& s, Point p) {
  double best = 1e18;
  for (size_t i = 0; i + 1 < s.points.size(); i++) {
    const Point a = s.points[i], b = s.points[i + 1];
    const double dx = b.x - a.x, dy = b.y - a.y, len2 = dx * dx + dy * dy;
    double t = len2 > 0 ? ((p.x - a.x) * dx + (p.y - a.y) * dy) / len2 : 0;
    t = std::max(0.0, std::min(1.0, t));
    best = std::min(best, std::hypot(p.x - a.x - t * dx, p.y - a.y - t * dy));
  }
  return best;
}

bool World::read(drawbot::Rgb& out) {
  if (!colorWorks || time_ - colorAt_ < 0.025) return false;
  colorAt_ = time_;
  // Average the paper under a round spot.
  const Point c = sensor();
  const int n = 4;
  double r = 0, g = 0, b = 0;
  int count = 0;
  for (int i = -n; i <= n; i++) {
    for (int j = -n; j <= n; j++) {
      if (i * i + j * j > n * n) continue;
      const Point p{c.x + i * body.spotRadius / n, c.y + j * body.spotRadius / n};
      drawbot::Rgb here{1, 1, 1};
      for (const Stroke& s : strokes)
        if (distanceToStroke(s, p) <= s.widthMm / 2) here = s.reflect;
      r += here.r; g += here.g; b += here.b; count++;
    }
  }
  // Paper does not read equal in all three channels on a real sensor either.
  auto counts = [&](double v, double paper) {
    return float(std::max(1.0, paper * (v / count) * (1 + noise(body.colorNoise))));
  };
  out = {counts(r, 1500), counts(g, 1300), counts(b, 1000)};
  return true;
}

double World::gapTo(const Disc& d) const {
  const Point f = at(body.frontAhead, 0);
  return std::hypot(d.x - f.x, d.y - f.y) - d.radius;
}

double World::sideOf(const Disc& d) const {
  return -(d.x - x) * std::sin(heading) + (d.y - y) * std::cos(heading);
}

bool World::read(uint16_t& mm) {
  if (!distanceWorks || time_ - distanceAt_ < 0.033) return false;
  distanceAt_ = time_;
  const Point f = at(body.frontAhead, 0);
  double best = 1e18;
  for (int ray = -5; ray <= 5; ray++) {
    const double a = heading + ray / 5.0 * body.coneDeg * M_PI / 180;
    for (const Disc& d : discs) {
      const double ox = d.x - f.x, oy = d.y - f.y;
      const double along = ox * std::cos(a) + oy * std::sin(a);
      const double off2 = ox * ox + oy * oy - along * along;
      if (along <= 0 || off2 > d.radius * d.radius) continue;
      best = std::min(best, along - std::sqrt(d.radius * d.radius - off2));
    }
  }
  mm = best > 1200 ? uint16_t(kNothingInRange)
                   : uint16_t(std::max(0.0, best + noise(body.distanceNoiseMm)));
  return true;
}

Stroke marker(std::vector<Point> pts, double width, const std::string& color) {
  if (color == "red") return {pts, width, {0.82f, 0.22f, 0.28f}, "#d8343c"};
  if (color == "green") return {pts, width, {0.28f, 0.68f, 0.38f}, "#2f9e5b"};
  if (color == "blue") return {pts, width, {0.20f, 0.42f, 0.78f}, "#2f6fd0"};
  return {pts, width, {0.12f, 0.12f, 0.12f}, "#222222"};
}

std::vector<Point> smooth(const std::vector<Point>& c, bool closed) {
  std::vector<Point> out;
  const int n = int(c.size());
  auto at = [&](int i) { return closed ? c[(i + n) % n] : c[std::max(0, std::min(n - 1, i))]; };
  for (int i = 0; i < (closed ? n : n - 1); i++) {
    const Point p0 = at(i - 1), p1 = at(i), p2 = at(i + 1), p3 = at(i + 2);
    for (int s = 0; s < 12; s++) {
      const double t = s / 12.0, t2 = t * t, t3 = t2 * t;
      auto f = [&](double a, double b, double d, double e) {
        return 0.5 * (2 * b + (d - a) * t + (2 * a - 5 * b + 4 * d - e) * t2 + (3 * b - a - 3 * d + e) * t3);
      };
      out.push_back({f(p0.x, p1.x, p2.x, p3.x), f(p0.y, p1.y, p2.y, p3.y)});
    }
  }
  out.push_back(closed ? out.front() : c.back());
  return out;
}

}  // namespace sim
