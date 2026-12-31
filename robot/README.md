# DrawBot robot code

The robot follows the edge of a marker line, waits when something is in front, and searches when it loses the line. It is C++ for an ESP32, using the recommended parts list, which is not confirmed yet.

**Tested only in simulation.** The program builds with the real Arduino tools (esp32 board package 3.3.12), but it has never run on a robot.

## Where things are

| Folder | What it holds |
| --- | --- |
| `firmware/DrawBot/src/core` | Behavior. No hardware in here. All settings are in `Config.h`. |
| `firmware/DrawBot/src/esp32` | One file per part: wheels, color sensor, distance sensor, Wi-Fi. Pins are in `Pins.h`. |
| `sim`, `tests` | A simulated robot on simulated paper, running the same behavior code. |
| `docs/TUNING.md` | What to measure and adjust on the real robot. |

## Try it without a robot

You need CMake and a C++ compiler. Run these in this `robot` folder.

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The `drawbot_sim` program in `build` writes `trip.svg`, a picture of one simulated trip. Open it in a browser.

## Put it on the robot

1. In the Arduino IDE, install the **esp32** board package by Espressif, version 3.0 or newer.
2. Install these libraries: **Adafruit TCS34725**, **VL53L0X** by Pololu, and both **ESP Async WebServer** and **Async TCP** by ESP32Async. Accept any extra libraries they ask for.
3. Change the Wi-Fi password in `firmware/DrawBot/Settings.h`. Don't commit your real one, because this repository is public.
4. Open `firmware/DrawBot/DrawBot.ino`, choose the board **ESP32 Dev Module**, and upload.
5. Follow `docs/TUNING.md` with the wheels off the ground first.
6. Connect a phone to the `DrawBot` Wi-Fi and open `http://192.168.4.1`.

After changing the control page, run `python3 tools/embed_page.py ../web/index.html` and upload again.

## Change a part

Write a class for `ColorSensor`, `DistanceSensor` or `DriveTrain` from `src/core/Hardware.h`, and use it in `DrawBot.ino`. For four driven wheels, list two pins per side in `Pins.h`.

## The grabber

The grabber is designed but not built yet, so it is switched off. To switch it on, remove the `//` from the two lines marked "attachment" in `DrawBot.ino`.

With a grabber, the robot stops at an object and watches it for 3 seconds. If it stands still, the robot creeps closer, turns left and right to find its middle, drives up to it, and stops. Then one servo hoists it over and drops it behind. It drives on only once the sensor sees a clear way. If something is still there, it backs up a little and tries once more, then waits. Without a grabber, it just stops and waits.

## Add an attachment

Write a class like `src/esp32/ServoGrabber.h`, then add the two lines marked "attachment" in `DrawBot.ino`. The control page makes a button for each action by itself. While an attachment is moving, it can keep the wheels still.
