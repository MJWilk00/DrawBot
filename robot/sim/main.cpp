// Draws one simulated trip as a picture: ./drawbot_sim trip.svg
#include <cstdio>

#include "Run.h"

using namespace sim;
using drawbot::RobotState;

int main(int argc, char** argv) {
  const char* path = argc > 1 ? argv[1] : "trip.svg";
  Run r(3);
  r.world.strokes = {marker(doodle(), 10, "blue"),
                     marker({{560, 40}, {520, 280}}, 10, "red")};  // a decoy color
  const Point start = r.world.strokes[0].points[0], next = r.world.strokes[0].points[1];
  // Another robot stands in the way on the right, then drives off.
  r.world.discs = {{820, 300, 45, 0, 0}};
  r.placeAt(start.x, start.y, std::atan2(next.y - start.y, next.x - start.x));
  r.prepare(drawbot::ColorName::Blue);
  r.robot.start(r.world.nowMs());

  Point blockedAt{0, 0}, other{0, 0};
  bool blocked = false;
  double blockedS = 0;
  RobotState last = RobotState::Stopped;
  for (int tick = 0; tick < 52 * 20; tick++) {
    if (tick == 520) r.world.discs[0].vx = 60;
    if (tick == 700) r.world.y -= 25;  // a child nudges it
    r.advance(0.05);
    const RobotState s = r.robot.state();
    if (s != last) printf("%5.1f s  %s\n", r.world.nowMs() / 1000.0, stateText(s));
    if (s == RobotState::Blocked) {
      if (!blocked) { blockedAt = r.world.sensor(); other = {r.world.discs[0].x, r.world.discs[0].y}; }
      blocked = true;
      blockedS += 0.05;
    }
    last = s;
  }
  printf("covered %.0f%% of the line, waited %.1f s\n", 100 * r.covered(r.world.strokes[0]), blockedS);

  FILE* f = fopen(path, "w");
  if (!f) { perror(path); return 1; }
  fprintf(f, "<svg xmlns='http://www.w3.org/2000/svg' viewBox='60 20 860 540' font-family='sans-serif' font-size='17'>"
             "<rect x='60' y='20' width='860' height='540' fill='#fff'/>");
  auto line = [&](const std::vector<Point>& p, size_t a, size_t b, const char* css, double w, double op) {
    fprintf(f, "<polyline fill='none' stroke-linecap='round' stroke-linejoin='round' stroke='%s' stroke-width='%g' stroke-opacity='%g' points='", css, w, op);
    for (size_t i = a; i < b; i++) fprintf(f, "%.1f,%.1f ", p[i].x, p[i].y);
    fprintf(f, "'/>");
  };
  for (const Stroke& s : r.world.strokes) line(s.points, 0, s.points.size(), s.css.c_str(), s.widthMm, 0.35);
  for (size_t a = 0; a + 1 < r.trail.size();) {
    size_t b = a + 1;
    while (b < r.trail.size() && r.stateAt[b] == r.stateAt[a]) b++;
    line(r.trail, a, std::min(b + 1, r.trail.size()), r.stateAt[a] == RobotState::Searching ? "#f08a00" : "#111", 2, 1);
    a = b;
  }
  if (blocked) {
    fprintf(f, "<circle cx='%.0f' cy='%.0f' r='45' fill='#999' fill-opacity='.35' stroke='#777'/>"
               "<circle cx='%.0f' cy='%.0f' r='7' fill='#c00'/>", other.x, other.y, blockedAt.x, blockedAt.y);
  }
  fprintf(f, "<text x='80' y='545'>Black: path of the color sensor. Orange: searching. Red dot: waited here for the gray robot.</text></svg>\n");
  fclose(f);
  return 0;
}
