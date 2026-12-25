# Ralphy Boy: XbotiX 2025

Firmware for an autonomous robot built for the XbotiX 2025 robotics competition. It runs five tasks in sequence on an Arduino Mega 2560, using a gripper arm, a ball feeder, two colour sensors and an on-board menu.

<img src="docs/robot.jpg" alt="The robot from above, showing its gripper and rotating ball feeder" width="480">

## Tasks

| Task | What the robot does |
|---|---|
| 1. Boxes | Follows the line, picks up two boxes, identifies their colour and carries them to the drop-off, crossing a ramp on the way |
| 2. Towers | Navigates between posts, reads their colours and saves the result as a code |
| 3. Maze | Follows walls into the maze cells, collects five balls and stores them in the feeder by colour |
| 4. Targets | Combines the tower and ball codes to work out the two target boxes, then turns to aim at each |
| 5. Battery | Travels the line grid to the battery cells, picks up the battery, places it and drives to the end |

A run can start from any task and continues through the rest. Codes are kept in EEPROM, so they survive a restart.

## Hardware

| Part | Use |
|---|---|
| Arduino Mega 2560 | Main controller |
| 2 DC motors with encoders | Drive, with closed-loop speed control |
| 8-channel QTR array | Line following and junction detection |
| VL53L0X time-of-flight sensor | Distance to objects ahead |
| 2 ultrasonic sensors | Wall following in the maze |
| LDR with RGB LED | Box colour |
| Colour sensor with RGB LED | Tower colour |
| Arm: DC lift with encoder, stepper gripper, servo wrist | Handling boxes, balls and the battery |
| Stepper feeder with five slots | Sorting and storing balls |
| SH1107 128 × 128 OLED and 3 buttons | Menu |

## Software

Each mechanism has its own library in `lib/`. The arm and feeder use non-blocking state machines, so they can move at the same time.

| Library | Purpose |
|---|---|
| `Driver`, `MotorDriver`, `PID` | Wheel speed control and steering corrections |
| `SensorPanel`, `Sonic`, `Tof` | Line, wall and distance sensing |
| `ColorSensor` | Shared colour sorter interface with two implementations |
| `Arm`, `Feeder` | Mechanisms |
| `MenuSystem`, `Buttons` | On-board interface |

## Build and upload

Requires [PlatformIO](https://platformio.org). Library dependencies install automatically.

```bash
pio run -t upload
pio device monitor
```

## Using the robot

1. On power-up, jog the arm to its home position. The up and down buttons move it, a single press of OK switches between lift and gripper, and a double press saves.
2. Let the line sensor calibrate.
3. Use the menu to calibrate the colour sensors, test a mechanism, or choose a starting task under **Run From**.

## Known limitations

- Task 3 uses a preset list of ball colours; the sensor reading is commented out.
- The battery check in Task 5 always reports that a battery is present.

## Author

Nimesh Muthunayaka
