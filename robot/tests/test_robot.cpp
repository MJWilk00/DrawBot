// Runs the robot code against the simulated robot. No hardware needed.
#include <cmath>
#include <cstdio>
#include <cstring>

#include "../firmware/DrawBot/src/core/Grabber.h"
#include "../firmware/DrawBot/src/core/Messages.h"
#include "../sim/Run.h"

using namespace drawbot;
using namespace sim;

static int failures = 0;
static const char* current = "";
#define CHECK(x) \
  do { if (!(x)) { printf("FAIL %s: line %d: %s\n", current, __LINE__, #x); failures++; } } while (0)

static double startHeading(const Stroke& s) {
  return std::atan2(s.points[1].y - s.points[0].y, s.points[1].x - s.points[0].x);
}
static void go(Run& r, ColorName c, const Stroke& s) {
  r.placeAt(s.points[0].x, s.points[0].y, startHeading(s));
  r.prepare(c);
  r.robot.start(r.world.nowMs());
}
static Stroke straight(const char* color, double len = 1500) {
  return marker({{0, 0}, {len, 0}}, 10, color);
}

static void followsDoodleInEveryColor() {
  const char* names[] = {"red", "green", "blue", "black"};
  const ColorName colors[] = {ColorName::Red, ColorName::Green, ColorName::Blue, ColorName::Black};
  for (int c = 0; c < 4; c++) {
    for (unsigned seed = 1; seed <= 5; seed++) {
      Run r(seed);
      r.world.strokes = {marker(doodle(), 10, names[c])};
      go(r, colors[c], r.world.strokes[0]);
      r.advance(60);
      const double part = r.covered(r.world.strokes[0]);
      if (part < 0.99) printf("  %s seed %u covered %.2f state %s\n", names[c], seed, part, stateText(r.robot.state()));
      CHECK(part >= 0.99);
      CHECK(r.robot.state() == RobotState::Following || r.robot.state() == RobotState::Searching);
    }
  }
}

static void followsThinLineAfterLearningIt() {
  for (unsigned seed = 1; seed <= 5; seed++) {
    Run r(seed);
    r.world.strokes = {marker(doodle(), 5, "blue")};
    const Stroke& s = r.world.strokes[0];
    r.placeAt(s.points[0].x, s.points[0].y, startHeading(s));
    r.prepare(ColorName::Blue);
    CHECK(r.robot.learnLine());
    r.robot.start(r.world.nowMs());
    r.advance(80);
    const double part = r.covered(s);
    if (part < 0.99) printf("  thin seed %u covered %.2f state %s\n", seed, part, stateText(r.robot.state()));
    CHECK(part >= 0.99);
  }
}

static void turnsSharpCornersBothWays() {
  for (double side : {1.0, -1.0}) {
    for (unsigned seed = 1; seed <= 5; seed++) {
      Run r(seed);
      r.world.strokes = {marker({{0, 0}, {300, 0}, {300, side * 300}}, 10, "red")};
      go(r, ColorName::Red, r.world.strokes[0]);
      bool reachedEnd = false;
      r.advance(25, [&] {
        const Point p = r.world.sensor();
        if (std::hypot(p.x - 300, p.y - side * 300) < 20) reachedEnd = true;
      });
      CHECK(reachedEnd);
    }
  }
}

// Share of the line driven in the right order, without taking a wrong branch.
static double followedInOrder(Run& r, const std::vector<Point>& pts, double seconds) {
  std::vector<Point> fine;
  for (size_t i = 0; i + 1 < pts.size(); i++)
    for (int k = 0; k < 10; k++)
      fine.push_back({pts[i].x + (pts[i + 1].x - pts[i].x) * k / 10, pts[i].y + (pts[i + 1].y - pts[i].y) * k / 10});
  size_t at = 0;
  const size_t ahead = std::max<size_t>(3, size_t(fine.size() / 50));
  r.advance(seconds, [&] {
    const Point p = r.world.sensor();
    for (size_t j = at; j < std::min(at + ahead, fine.size()); j++)
      if (std::hypot(p.x - fine[j].x, p.y - fine[j].y) < 18) at = j;
  });
  return double(at) / (fine.size() - 1);
}

static void goesStraightOverItsOwnCrossing() {
  for (double width : {6.0, 10.0, 14.0}) {
    for (unsigned seed = 1; seed <= 4; seed++) {
      std::vector<Point> eight;
      for (int i = 0; i <= 200; i++) {
        const double a = i / 200.0 * 2 * M_PI + 0.9;
        eight.push_back({700 + 400 * std::sin(a), 460 + 240 * std::sin(2 * a)});
      }
      Run r(seed);
      r.world.strokes = {marker(eight, width, "blue")};
      go(r, ColorName::Blue, r.world.strokes[0]);
      CHECK(followedInOrder(r, eight, 60) > 0.97);
    }
  }
}

static void followsZigzag() {
  const std::vector<Point> zigzag = {{130, 650}, {380, 260}, {600, 650}, {820, 260}, {1040, 650}, {1270, 300}};
  for (unsigned seed = 1; seed <= 6; seed++) {
    Run r(seed);
    r.world.strokes = {marker(zigzag, 10, "blue")};
    go(r, ColorName::Blue, r.world.strokes[0]);
    CHECK(followedInOrder(r, zigzag, 100) > 0.97);
  }
}

static void findsLineAgainAfterBeingBumped() {
  for (double shift : {-25.0, 25.0}) {
    for (unsigned seed = 1; seed <= 5; seed++) {
      Run r(seed);
      r.world.strokes = {straight("green")};
      go(r, ColorName::Green, r.world.strokes[0]);
      r.advance(3);
      r.world.y += shift;
      bool searched = false;
      r.advance(8, [&] { searched = searched || r.robot.state() == RobotState::Searching; });
      CHECK(searched);
      CHECK(r.robot.state() == RobotState::Following);
      CHECK(std::abs(r.world.sensor().y) < 12);
    }
  }
}

static void stopsWhenLineEnds() {
  Run r;
  r.world.strokes = {straight("red", 300)};
  go(r, ColorName::Red, r.world.strokes[0]);
  r.advance(30);
  CHECK(r.robot.state() == RobotState::Lost);
  CHECK(r.world.wheelsStill());
  const Point p = r.world.sensor();
  CHECK(std::hypot(p.x - 300, p.y) < 120);
}

static void ignoresOtherColors() {
  for (unsigned seed = 1; seed <= 5; seed++) {
    Run r(seed);
    r.world.strokes = {straight("red"), marker({{400, -300}, {400, 300}}, 10, "blue")};
    go(r, ColorName::Red, r.world.strokes[0]);
    r.advance(20);
    CHECK(r.world.sensor().x > 700);
    CHECK(std::abs(r.world.sensor().y) < 15);
  }
  Run r;  // only the wrong color on the paper
  r.world.strokes = {straight("blue")};
  go(r, ColorName::Red, r.world.strokes[0]);
  r.advance(20);
  CHECK(r.robot.state() == RobotState::Lost);
}

static void stopsForObstacleAndGoesOnWhenRemoved() {
  for (unsigned seed = 1; seed <= 10; seed++) {
    Run r(seed);
    r.world.strokes = {straight("black")};
    r.world.discs = {{700, 0, 40, 0, 0}};
    go(r, ColorName::Black, r.world.strokes[0]);
    double closest = 1e9;
    r.advance(20, [&] { closest = std::min(closest, r.world.gapTo(r.world.discs[0])); });
    CHECK(r.robot.state() == RobotState::Blocked);
    CHECK(r.world.wheelsStill());
    CHECK(closest > 90 && closest < 130);
    r.world.discs.clear();
    r.advance(5);
    CHECK(r.robot.state() == RobotState::Following);
    CHECK(r.world.speed() > 20);
  }
}

static void waitsForCrossingRobot() {
  for (unsigned seed = 1; seed <= 10; seed++) {
    Run r(seed);
    r.world.strokes = {straight("black")};
    r.world.discs = {{600, -700, 60, 0, 80}};  // crosses the line at about 8.7 s
    go(r, ColorName::Black, r.world.strokes[0]);
    double closest = 1e9;
    bool blocked = false;
    r.advance(20, [&] {
      closest = std::min(closest, r.world.gapTo(r.world.discs[0]));
      blocked = blocked || r.robot.state() == RobotState::Blocked;
    });
    CHECK(blocked);
    CHECK(closest > 20);
    CHECK(r.world.sensor().x > 700);  // carried on afterwards
  }
}

static void stopsWhenASensorFails() {
  for (int which = 0; which < 2; which++) {
    Run r;
    r.world.strokes = {straight("red")};
    go(r, ColorName::Red, r.world.strokes[0]);
    r.advance(2);
    CHECK(r.world.speed() > 20);
    (which ? r.world.colorWorks : r.world.distanceWorks) = false;
    r.advance(0.8);
    CHECK(r.robot.state() == RobotState::Error);
    CHECK(strcmp(r.robot.fault(), which ? "color sensor" : "distance sensor") == 0);
    CHECK(r.world.wheelsStill());
    r.robot.stop();
    r.robot.start(r.world.nowMs());  // still broken, so it must refuse
    CHECK(r.robot.state() == RobotState::Error);
    r.world.colorWorks = r.world.distanceWorks = true;
    r.advance(0.2);
    r.robot.start(r.world.nowMs());
    CHECK(r.robot.state() == RobotState::Following);
  }
}

struct FakeLift : Attachment {
  int running = -1, done = -1;
  bool halted = false;
  const char* id() const override { return "lift"; }
  const char* title() const override { return "Lifter"; }
  int actionCount() const override { return 2; }
  Action action(int i) const override { return i ? Action{"down", "Put down"} : Action{"up", "Lift up"}; }
  void run(int i) override { running = i; }
  int finished() const override { return done; }
  void update(const RobotView&, uint32_t) override {}
  bool holdsRobot() const override { return running >= 0; }
  void halt() override { halted = true; }
};

static void messagesAndAttachments() {
  Run r;
  FakeLift lift;
  CHECK(r.robot.attach(lift));
  r.world.strokes = {straight("green")};
  r.placeAt(0, 0, 0);
  r.prepare(ColorName::Red);
  Messages messages(r.robot);
  typedef Messages::Reply Reply;
  auto send = [&](const char* m) { return messages.receive(m, false, r.world.nowMs()); };
  char text[400];

  r.advance(1);
  CHECK(r.world.wheelsStill());  // never moves before "start"
  CHECK(send("{\"type\":\"hello\"}") == Reply::Info);
  messages.writeInfo(text, sizeof text);
  CHECK(!strcmp(text, "{\"type\":\"info\",\"name\":\"DrawBot\",\"version\":1,\"attachments\":[{\"id\":\"lift\","
                      "\"name\":\"Lifter\",\"actions\":[{\"id\":\"up\",\"name\":\"Lift up\"},"
                      "{\"id\":\"down\",\"name\":\"Put down\"}]}]}"));
  char tiny[20];
  messages.writeInfo(tiny, sizeof tiny);  // must not write past the end
  CHECK(strlen(tiny) == 19);

  CHECK(send("{\"type\": \"set_color\", \"color\": \"green\"}") == Reply::Status);
  CHECK(r.robot.color() == ColorName::Green);
  send("{\"type\":\"set_color\",\"color\":\"plaid\"}");
  CHECK(r.robot.color() == ColorName::Green);
  CHECK(send("nonsense") == Reply::None);
  CHECK(send("{\"type\":") == Reply::None);
  CHECK(send("{\"type\":\"ping\"}") == Reply::None);
  send("{\"type\":\"start\"}");
  r.advance(2);
  CHECK(r.robot.state() == RobotState::Following);
  CHECK(!r.robot.learnPaper());  // not while moving
  messages.writeStatus(text, sizeof text);
  CHECK(strstr(text, "\"state\":\"following\",\"target\":\"green\",\"seen\":\"green\",\"rgb\":["));
  CHECK(strstr(text, "\"distance_cm\":null"));

  send("{\"type\":\"attachment\",\"id\":\"laser\",\"action\":\"up\"}");
  send("{\"type\":\"attachment\",\"id\":\"lift\",\"action\":\"spin\"}");
  CHECK(lift.running == -1);
  send("{\"type\":\"attachment\",\"id\":\"lift\",\"action\":\"down\"}");
  CHECK(lift.running == 1);
  r.advance(1);
  CHECK(r.robot.state() == RobotState::Holding);
  messages.writeStatus(text, sizeof text);
  CHECK(strstr(text, "\"state\":\"busy\""));
  CHECK(r.world.wheelsStill());
  lift.running = -1;
  lift.done = 1;
  r.advance(1);
  CHECK(r.robot.state() == RobotState::Following);
  messages.writeStatus(text, sizeof text);
  CHECK(strstr(text, "\"attachments\":{\"lift\":\"down\"}}"));

  send("{\"type\":\"stop\"}");
  send("{\"type\":\"stop\"}");
  CHECK(lift.halted);
  r.advance(0.5);
  CHECK(r.robot.state() == RobotState::Stopped);
  CHECK(r.world.wheelsStill());
}

static void straightTestStopsByItself() {
  Run r;
  r.placeAt(0, 0, 0);
  r.prepare(ColorName::Red);
  Messages messages(r.robot);
  messages.receive("{\"type\":\"test_straight\"}", false, r.world.nowMs());
  r.advance(2);
  CHECK(r.world.speed() > 20);
  r.advance(2);
  CHECK(r.robot.state() == RobotState::Stopped);
  CHECK(r.world.wheelsStill());
  CHECK(r.world.sensor().x > 120);
}

static void stopsWhenPageGoesSilent() {
  for (bool closed : {false, true}) {
    Run r;
    r.world.strokes = {straight("red")};
    r.placeAt(0, 0, 0);
    r.prepare(ColorName::Red);
    Messages messages(r.robot);
    messages.receive("{\"type\":\"start\"}", true, r.world.nowMs());
    for (int i = 0; i < 5; i++) {
      r.advance(1, [&] { messages.update(r.world.nowMs()); });
      messages.receive("{\"type\":\"ping\"}", true, r.world.nowMs());
    }
    CHECK(r.robot.state() == RobotState::Following);
    if (closed) messages.disconnected();
    r.advance(closed ? 0.5 : 3.5, [&] { messages.update(r.world.nowMs()); });
    CHECK(r.robot.state() == RobotState::Stopped);
    CHECK(r.world.wheelsStill());
  }
}

static void staysStoppedWhenPathClears() {
  Run r;
  r.world.strokes = {straight("red")};
  r.world.discs = {{300, 0, 40, 0, 0}};
  go(r, ColorName::Red, r.world.strokes[0]);
  r.advance(8);
  CHECK(r.robot.state() == RobotState::Blocked);
  r.robot.stop();
  r.world.discs.clear();
  r.advance(3);
  CHECK(r.robot.state() == RobotState::Stopped);
  CHECK(r.world.wheelsStill());
}

// A grabber in the simulation: takes the object if it is in reach.
struct SimGrabber : Grabber {
  explicit SimGrabber(World& w) : world(w) {}
  World& world;
  int failFirst = 0;       // this many grabs slip off the object
  int grabs = 0, drops = 0;
  bool holding = false, movedWhileDriving = false;
  float angle = 0;
  bool beginServo() override { return true; }
  void moveServo(float a) override {
    if (a != angle && !world.wheelsStill()) movedWhileDriving = true;
    const float thumbShut = 45;
    if (angle < thumbShut && a >= thumbShut) {
      const bool inReach = !world.discs.empty() && std::abs(world.gapTo(world.discs[0]) - 66) <= 6 &&
                           std::abs(world.sideOf(world.discs[0])) <= 5;
      if (++grabs > failFirst && inReach) {
        world.discs.erase(world.discs.begin());
        holding = true;
      }
    }
    if (holding && a >= kDropAngle) {
      holding = false;
      drops++;
    }
    angle = a;
  }
};

static void grabsObjectThenGoesOn() {
  for (unsigned seed = 1; seed <= 10; seed++) {
    Run r(seed);
    SimGrabber g(r.world);
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    r.world.discs = {{500, 0, 20, 0, 0}, {1000, 0, 20, 0, 0}};
    go(r, ColorName::Black, r.world.strokes[0]);
    r.advance(60);
    CHECK(g.grabs == 2);
    CHECK(g.drops == 2);  // behind the robot
    CHECK(g.angle == 0);
    CHECK(!g.movedWhileDriving);
    CHECK(r.world.sensor().x > 1050);
  }
}

static void backsUpBeforeSecondTry() {
  for (unsigned seed = 1; seed <= 5; seed++) {
    Run r(seed);
    SimGrabber g(r.world);
    g.failFirst = 1;
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    r.world.discs = {{500, 0, 20, 0, 0}};
    go(r, ColorName::Black, r.world.strokes[0]);
    double farthest = 0;
    r.advance(45, [&] {
      if (g.grabs == 1 && !r.world.discs.empty())
        farthest = std::max(farthest, r.world.gapTo(r.world.discs[0]));
    });
    CHECK(farthest > 95 && farthest < 135);  // about 50 mm further away
    CHECK(g.grabs == 2 && g.drops == 1);
    CHECK(!g.movedWhileDriving);
    CHECK(r.robot.state() == RobotState::Following);
  }
}

static void aimsAtObjectBesideTheMiddle() {
  for (double side : {-14.0, 14.0}) {
    for (unsigned seed = 1; seed <= 5; seed++) {
      Run r(seed);
      SimGrabber g(r.world);
      r.robot.attach(g);
      r.world.strokes = {straight("black")};
      r.world.discs = {{500, side, 20, 0, 0}};
      go(r, ColorName::Black, r.world.strokes[0]);
      r.advance(30);
      CHECK(g.grabs == 1 && g.drops == 1);
      CHECK(r.robot.state() == RobotState::Following);
    }
  }
}

static void doesNotGrabWideThings() {
  for (unsigned seed = 1; seed <= 5; seed++) {
    Run r(seed);
    SimGrabber g(r.world);
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    r.world.discs = {{900, 0, 300, 0, 0}};
    go(r, ColorName::Black, r.world.strokes[0]);
    r.advance(40);
    CHECK(g.grabs == 0);
    CHECK(r.robot.state() == RobotState::Blocked);
  }
}

static void doesNotGrabCrossingRobot() {
  for (unsigned seed = 1; seed <= 10; seed++) {
    Run r(seed);
    SimGrabber g(r.world);
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    r.world.discs = {{600, -700, 60, 0, 80}};
    go(r, ColorName::Black, r.world.strokes[0]);
    bool blocked = false;
    r.advance(20, [&] { blocked = blocked || r.robot.state() == RobotState::Blocked; });
    CHECK(blocked);
    CHECK(g.grabs == 0);
    CHECK(r.world.sensor().x > 700);
  }
}

static void givesUpOnObjectItCannotLift() {
  Run r;
  SimGrabber g(r.world);
  g.failFirst = 99;
  r.robot.attach(g);
  r.world.strokes = {straight("black")};
  r.world.discs = {{500, 0, 20, 0, 0}};
  go(r, ColorName::Black, r.world.strokes[0]);
  double closest = 1e9;
  r.advance(60, [&] { closest = std::min(closest, r.world.gapTo(r.world.discs[0])); });
  CHECK(g.grabs == 2);
  CHECK(closest > 15);
  CHECK(r.robot.state() == RobotState::Blocked);
  CHECK(r.world.wheelsStill());
}

// The batteries cannot feed wheels and grabber at once, so the page's grab
// button must not make them overlap either.
static void grabButtonNeverOverlapsWheels() {
  for (bool driving : {true, false}) {
    Run r;
    SimGrabber g(r.world);
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    go(r, ColorName::Black, r.world.strokes[0]);
    Messages messages(r.robot);
    r.advance(3);
    if (!driving) r.robot.stop();
    r.advance(1);
    messages.receive("{\"type\":\"attachment\",\"id\":\"grabber\",\"action\":\"grab\"}", true, r.world.nowMs());
    r.advance(1);
    messages.receive("{\"type\":\"start\"}", true, r.world.nowMs());
    r.advance(15);
    CHECK(g.grabs == 1);
    CHECK(!g.movedWhileDriving);
    CHECK(r.robot.state() == RobotState::Following);
  }
}

static void stopWorksDuringGrab() {
  for (bool whileLifting : {false, true}) {
    Run r;
    SimGrabber g(r.world);
    r.robot.attach(g);
    r.world.strokes = {straight("black")};
    r.world.discs = {{500, 0, 20, 0, 0}};
    go(r, ColorName::Black, r.world.strokes[0]);
    bool stopped = false;
    r.advance(30, [&] {
      const bool now = whileLifting ? g.holding && g.angle >= 90 : r.robot.state() == RobotState::Approaching;
      if (now && !stopped) { r.robot.stop(); stopped = true; }
    });
    CHECK(stopped);
    CHECK(r.robot.state() == RobotState::Stopped);
    CHECK(r.world.wheelsStill());
    if (whileLifting) {
      CHECK(g.angle < 95 && g.holding);  // frozen, nothing dropped
      r.robot.start(r.world.nowMs());
      r.advance(12);
      CHECK(g.drops == 1);
      CHECK(r.robot.state() == RobotState::Following);
    } else {
      CHECK(g.grabs == 0);
    }
  }
}

int main() {
  struct { const char* name; void (*run)(); } tests[] = {
      {"follows a doodle in every color", followsDoodleInEveryColor},
      {"follows a thin line after learning it", followsThinLineAfterLearningIt},
      {"turns sharp corners both ways", turnsSharpCornersBothWays},
      {"goes straight over its own crossing", goesStraightOverItsOwnCrossing},
      {"follows a zigzag", followsZigzag},
      {"finds the line again after a bump", findsLineAgainAfterBeingBumped},
      {"stops when the line ends", stopsWhenLineEnds},
      {"ignores other colors", ignoresOtherColors},
      {"stops for an obstacle, goes on when removed", stopsForObstacleAndGoesOnWhenRemoved},
      {"waits for a crossing robot", waitsForCrossingRobot},
      {"stops when a sensor fails", stopsWhenASensorFails},
      {"messages and attachments", messagesAndAttachments},
      {"grabs an object, then goes on", grabsObjectThenGoesOn},
      {"backs up before a second try", backsUpBeforeSecondTry},
      {"aims at an object beside the middle", aimsAtObjectBesideTheMiddle},
      {"does not grab wide things", doesNotGrabWideThings},
      {"does not grab a crossing robot", doesNotGrabCrossingRobot},
      {"gives up on an object it cannot lift", givesUpOnObjectItCannotLift},
      {"grab button never overlaps the wheels", grabButtonNeverOverlapsWheels},
      {"stop works during a grab", stopWorksDuringGrab},
      {"straight test stops by itself", straightTestStopsByItself},
      {"stops when the control page goes silent", stopsWhenPageGoesSilent},
      {"stays stopped when the path clears", staysStoppedWhenPathClears},
  };
  for (auto& t : tests) {
    current = t.name;
    const int before = failures;
    t.run();
    printf("%s  %s\n", failures == before ? "ok  " : "FAIL", t.name);
  }
  return failures ? 1 : 0;
}
