# Tuning the real robot

The numbers in the code were chosen in simulation. Work through this list in order, because each step depends on the one before. Settings are in `firmware/DrawBot/src/core/Config.h` unless another file is named.

To send a message by hand, open the Arduino Serial Monitor at 115200 baud with "New Line" selected, and paste it. The robot prints its status twice a second.

## 1. Wheels, with the robot held off the ground

Settings are in `src/esp32/ServoWheels.h`.

- [ ] Send `{"type":"start"}` with the sensor over the line. Both wheels should turn forward. If one runs backward, swap its sign in `drive()`.
- [ ] If a wheel creeps or the two sides differ a lot, adjust `kLeftNeutralUs` or `kRightNeutralUs`, or turn the small screw on the servo.
- [ ] `kDeadUs`: the smallest pulse change that makes a wheel move. Raise it if the wheels hum without turning.

## 2. Color

- [ ] Mount the sensor 5 to 10 mm above the paper and shade it from room light. This height is a guess.
- [ ] Put the sensor over blank paper and press "This is blank paper" on the control page.
- [ ] Choose the color on the page. Center the sensor on a line drawn with your real marker, and press "This is my line". `match` should now read near 100 on the line and 0 on paper.
- [ ] Learned colors are forgotten when the power goes off. Until saving is added, learn them again each time.
- [ ] If you get the error `color sensor` in bright light, too much light is reaching the sensor. Shade it better, or lower the gain in `Tcs34725Color.h`.

Use a wide marker. The simulation passes with 10 mm lines, and with 5 mm lines after learning them.

## 3. Stopping, before any speed increase

- [ ] Push a box toward the front and watch `distance_cm`. If it shows something when nothing is there, the sensor sees the floor: tilt it up or mount it higher.
- [ ] `stopMm` is 120. Drive at a box and measure the gap that is left. Raise `stopMm` if it is too small.
- [ ] Unplug each sensor in turn, with the power off while you do it. The robot must refuse to start.
- [ ] Turn off the phone's Wi-Fi while the robot drives. It must stop within about 3 seconds.

## 4. Following

- [ ] Set `sensorOnLeft` to match the slot that holds the color sensor. True is the left slot, seen from behind.
- [ ] Wheel balance: on the floor, send `{"type":"test_straight"}` over USB. The robot drives ahead for 3 seconds. If it curves right, lower `kLeftScale` in `src/esp32/ServoWheels.h` a little; if it curves left, lower `kRightScale`. Repeat until it runs nearly straight. Grabbing depends on this: with wheels 16% apart, fewer than half the grabs worked in simulation.
- [ ] `searchTurnDegPerSec`: time how long a full turn takes during a search, and divide 360 by the seconds. The search angles depend on it.
- [ ] Wobbles from side to side: lower `steerP`, or raise `steerD` a little.
- [ ] Runs wide in curves: raise `steerP`, or lower `cruiseDrive` and `curveDrive`.
- [ ] Turns off at a crossing: raise `holdMs`. Overshoots in tight bends: lower `suddenMs`.
- [ ] Raise `cruiseDrive` last, in small steps, then repeat step 3.

Low batteries make the servos slower, so tune with charged ones.

## 5. Grabber, once it is built

- [ ] The grabber servo jumps to its waiting position when the power comes on. Keep hands and faces clear.
- [ ] Before fitting the servo, set `kWaitUs` and `kDropUs` in `src/esp32/ServoGrabber.h`. Start with the values given and widen them about 25 at a time. Stop as soon as the servo buzzes or stops turning, because going past its limit can strip the gears. If it turns the wrong way, swap the two values.
- [ ] Measure the real swing from waiting to drop. The design needs 175 degrees, and at least 165. Many small servos turn less, so check before you print.
- [ ] `kGrabAtMm` in `src/core/Grabber.h`: the robot should come to rest with `distance_cm` at 6 or 7 (60 to 72 mm).
- [ ] Check that the waiting bucket never shows up in `distance_cm`. The sensor looks through the window in the bucket. If it sees the edge, the robot thinks the way is blocked.
- [ ] `backUpMs`: before a second try the robot should back up about 50 mm. It cannot see behind itself.
- [ ] Aiming: the robot turns left and right until a block leaves its view, then faces the middle. If it stops off to one side, check the wheel balance first. If it refuses real blocks, raise `aimMaxDeg` a little.
- [ ] `watchMs`: how long an object must stand still before it is grabbed.

## Known limits

- With a grabber, a wall is left alone because it is too wide, but a robot parked with a corner toward this one, or a hand held still, can still look like an object.
- **Blocks on bends can be pushed aside.** The distance sensor looks straight ahead, so in a tight bend it may never see a block on the line. Code cannot fix that. Put blocks on straight or gently curved parts.
- The distance sensor looks straight ahead in a narrow cone. It can miss a robot that comes in from the side until that robot is in front.
- The robot has no edge sensor, so it can drive off a table. Use it on the floor.
- One color sensor goes straight over a crossing at a wide angle, as in a figure eight. Where a line crosses or touches itself at a narrow angle, it may still take the wrong branch. Very sharp corners can take a few seconds of searching, or get lost.
- A second color sensor is not worth adding yet. In a simple simulated trial it helped a little on narrow crossings (49 of 55 random doodles instead of 44). It would also need extra wiring, because both would have the same address.
- After an obstacle clears, the robot waits 0.7 seconds and then moves by itself.
- When it searches near a wall it may stop as "blocked" and wait until it is moved.
