# CEG-4330-Coursework

Coursework for CEG-4330 (Embedded Systems, Wright State University). All firmware
targets the **Freenove ESP32 WROVER** board and is built with
[PlatformIO](https://platformio.org/) using the Arduino framework.

## Repository layout

| Path                           | Contents                                                                                       |
| ------------------------------ | ---------------------------------------------------------------------------------------------- |
| `Project_1/` … `Project_6/`    | Lab projects. Each is a standalone PlatformIO project (`platformio.ini` + `src/`).             |
| `Midterm/`                     | Midterm solutions — standalone sketches; copy one into a project's `src/` to build it.         |
| `Final/`                       | Final-exam solutions — same usage (`problem_1` targets an Arduino Uno, `problem_2` the ESP32). |

### Projects at a glance

| Project     | Topic                                                                                   |
| ----------- | --------------------------------------------------------------------------------------- |
| `Project_1` | Intro sketch: GPIO + timing                                                             |
| `Project_2` | 4x4 keypad scanning                                                                     |
| `Project_3` | IR remote receiver (GPIO + deep sleep)                                                  |
| `Project_4` | PWM output + input-signal measurement; also builds for Arduino Uno (`src/main_uno.cpp`) |
| `Project_5` | WiFi camera stream + JSON command server over TCP (ArduinoJson)                         |
| `Project_6` | Same idea as Project_5, refactored into modules with FreeRTOS tasks                     |

## Python clients (Projects 5 and 6)

The firmware serves the camera feed on TCP port 8000 and JSON messages/commands on
TCP port 8001. The ESP32 prints its IP address on Serial at boot.

```sh
cd Project_6
python3 -m venv .venv && source .venv/bin/activate
pip install opencv-python
python project6_client.py <esp32-ip>
python project6_client.py <esp32-ip> --no-video
```

Interactive commands: `pwm <freq_Hz> <duty_%>`, `led on|off`, `send <text>`, `help`, `quit`.

## WiFi credentials

- **Project_6**: copy `Project_6/include/secrets.example.hpp` to
  `Project_6/include/secrets.hpp` and fill in `SSID`/`PASSWORD`. The file is
  git-ignored, so it never enters git history or a `git archive` export.
- **Project_5**: edit the `SSID`/`PASSWORD` defines at the top of `src/main.cpp`.
