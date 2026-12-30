#pragma once
// Every number that changes how DrawBot behaves. Values marked TUNE were chosen
// in simulation and must be checked on the real robot (see docs/TUNING.md).
//
// Drive values are fractions of full servo speed, from -1 to 1.
#include <stdint.h>

namespace drawbot {

struct Config {
  // Line following. "match" is how much of the line color the sensor sees:
  // 0 = bare paper, 1 = centered on the line.
  float cruiseDrive = 0.24f;     // TUNE forward speed on an easy line
  float curveDrive = 0.10f;      // TUNE forward speed when far off the edge
  float steerP = 0.42f;          // TUNE turn harder for the same error
  float steerD = 0.020f;         // TUNE damping, reduces wobble
  float edgeTarget = 0.5f;       // match to hold: 0.5 is the edge of the line
  float lostMatch = 0.10f;       // below this the line is out of view
  float foundMatch = 0.40f;      // above this a search has found the line
  uint32_t lostAfterMs = 180;    // out of view this long starts a search
  uint32_t crossingMs = 900;     // keep straight this long over another color

  // Search: turn on the spot, one way and then the other, wider each time.
  float searchDrive = 0.20f;              // TUNE turning speed
  float searchTurnDegPerSec = 53.0f;      // TUNE measured turn rate at searchDrive
  float searchAnglesDeg[4] = {35, 70, 105, 105};  // measured from straight ahead

  // Obstacles.
  uint16_t stopMm = 120;         // TUNE stop at or below this distance
  uint16_t slowMm = 250;         // start slowing down here
  uint16_t resumeMm = 160;       // the way counts as clear beyond this...
  uint32_t resumeAfterMs = 700;  // ...once it has stayed clear this long

  // Only with a grabber fitted: grab what stands still, leave alone what moves.
  uint32_t watchMs = 3000;       // TUNE must stand still this long first
  uint16_t steadyMm = 20;        // a bigger jump in distance means it moved
  float approachFactor = 0.5f;   // TUNE share of normal speed when creeping up
  uint32_t approachTimeoutMs = 8000;
  uint32_t backUpMs = 1700;      // TUNE backs up about 50 mm before a second try
  int grabTries = 2;             // then wait until someone clears the way

  // A sensor silent for longer than this stops the robot with a fault.
  uint32_t colorTimeoutMs = 200;
  uint32_t distanceTimeoutMs = 300;
  // No message from the control page for this long stops the robot.
  uint32_t linkTimeoutMs = 3000;
};

}  // namespace drawbot
