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

- [ ] `searchTurnDegPerSec`: time how long a full turn takes during a search, and divide 360 by the seconds. The search angles depend on it.
- [ ] Wobbles from side to side: lower `steerP`, or raise `steerD` a little.
- [ ] Runs wide in curves: raise `steerP`, or lower `cruiseDrive` and `curveDrive`.
- [ ] Raise `cruiseDrive` last, in small steps, then repeat step 3.

Low batteries make the servos slower, so tune with charged ones.

## 5. Grabber, once it is built

- [ ] The arm moves to straight up as soon as the power comes on. Keep fingers clear.
- [ ] Set the four pulse widths in `src/esp32/ServoGrabber.h`, with the arm unloaded. Start with the values given and widen them about 25 at a time. Stop as soon as a servo buzzes or stops turning, because going past its limit can strip the gears. If a joint moves the wrong way, swap its two values.
- [ ] The arm needs at least 174 degrees of real swing from grab to drop. With less, the object can fall back on the arm. Don't use the grabber until it reaches that.
- [ ] `kClawHold` in `src/core/Grabber.h`: just past touching the object. If the claw servo buzzes or gets warm, lower it.
- [ ] `kGrabAtMm` in `src/core/Grabber.h`: the robot should stop with the object about 55 mm from the sensor plate, 8 mm either way. Check with a ruler.
- [ ] Check that the raised or lowered arm never shows up in `distance_cm`. If it does, the robot thinks the way is blocked.
- [ ] `watchMs`: how long an object must stand still before it is grabbed.

## Known limits

- With a grabber, a robot that parks in front, or a hand held still, looks the same as an object after 3 seconds. The sensor only measures distance.
- The distance sensor looks straight ahead in a narrow cone. It can miss a robot that comes in from the side until that robot is in front.
- The robot has no edge sensor, so it can drive off a table. Use it on the floor.
- One color sensor follows the edge of a line. On lines that cross in the same color, it may take the other branch.
- After an obstacle clears, the robot waits 0.7 seconds and then moves by itself.
- When it searches near a wall it may stop as "blocked" and wait until it is moved.
