# Arduino Paddle

[![Tests and board build](https://github.com/alirezaprf/arduino-paddle/actions/workflows/test.yml/badge.svg)](https://github.com/alirezaprf/arduino-paddle/actions/workflows/test.yml)
![C++](https://img.shields.io/badge/C%2B%2B-184f7d?logo=cplusplus)
![Arduino Mega 2560](https://img.shields.io/badge/Mega_2560-007c80?logo=arduino&logoColor=white)
[![MIT](https://img.shields.io/badge/license-MIT-237960)](LICENSE)

Two players, four buttons and one 8×8 LED matrix. The three LEDs on each paddle double as controls for the ball's next move. Hit the top to aim up, the middle to return straight or the bottom to aim down.

<p align="center">
  <img src="docs/rally.gif" width="300" alt="Amber LED matrix showing two paddle returns, a wall bounce, a miss and a new serve">
  <br>
  <em>Replay of a scripted match, rendered from the sketch’s output pins at reduced speed.</em>
</p>

I worked on this game as part of a microprocessor course group project at Amirkabir University of Technology. The [original sketch](https://github.com/alirezaprf/arduino-paddle/blob/d967ce0/pong/pong.ino) matches the submitted archive byte for byte. Its last write was **January 15, 2023 at 00:51 in Tehran** (January 14 at 21:21 UTC). The recovered snapshot uses that time. The replay, test harness and small fixes came later.

## How a frame becomes light

The sketch drives the display directly. It selects one line, turns on the LEDs for that line, waits one millisecond, blanks the outputs and moves to the next line. Two complete scans fit into one pass through `loop()`. The ball moves on alternate passes.

```mermaid
flowchart LR
    A["Read four buttons"] --> B["Move paddles"]
    B --> C{"Even loop?"}
    C -->|Yes| D["Advance ball and resolve contact"]
    C -->|No| E["Scan all eight lines twice"]
    D --> E
    E --> F["Increment clock"]
    F --> A
```

The delay calls alone account for **16 ms per loop** and **32 ms per ball step** during a rally. The actual elapsed time includes GPIO and game logic. A miss clears the board, pauses for 100 ms after a blank refresh, and restores the paddles and ball.

## Run without a board

A C++17 compiler is enough to run the [pin recorder and tests](tests/matrix.cpp). It includes the real Arduino sketch and supplies four small replacements for the hardware calls.

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Werror tests/matrix.cpp -o build/matrix
./build/matrix
```

The six checks cover scan order and idle levels, a complete rally and reset, paddle limits, all six contact zones, a stale LED regression and 10,000 loops of changing inputs.

To regenerate the animation, install Pillow in a Python environment and run the renderer. The gameplay stays in the sketch. Python converts the recorded pin states into amber pixels.

```bash
python -m pip install Pillow
python tools/replay.py build/matrix
```

## Compile for the original target

The archived Proteus circuit identifies an ATmega2560 and an orange 8×8 matrix. Open [pong/pong.ino](pong/pong.ino) in the Arduino IDE for a Mega 2560, or use Arduino CLI.

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:mega pong
```

With Arduino AVR Boards 1.8.8, the Mega 2560 build uses **3,076 bytes of program storage** out of 253,952. Global variables use **159 bytes of SRAM** out of 8,192. The SRAM figure excludes stack usage at runtime.

| Signal | Digital pins | Active level |
| --- | --- | --- |
| Matrix scan line | D0–D7 | LOW |
| Matrix pixel data | D8–D15 | HIGH |
| Right paddle up / down | D18 / D19 | LOW |
| Left paddle up / down | D20 / D21 | LOW |

These are the sketch's logical signals. The buttons use `INPUT` and expect a defined HIGH level when released. The simulation files and their machine-specific paths stay outside the repository. The tests exercise software behavior and do not establish physical wiring, electrical limits or button debounce.

[Display timing and collision notes](docs/design.md) · [MIT license](LICENSE)
