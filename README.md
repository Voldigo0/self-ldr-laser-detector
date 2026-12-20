# ESP32 LDR & Laser Tripwire Detector

An ESP32-based laser tripwire security system using an LDR sensor, 7-segment status display, dual indicator LEDs, and buzzer alerts.

## Demo

- **Photo:** `TODO: add hardware setup photo in media/`
- **Video:** `TODO: video link` (YouTube upload pending)

## Overview

This project monitors a laser beam aimed at a Light Dependent Resistor (LDR) connected to an ESP32 (`GPIO 34`). While the laser beam hits the LDR (`analogRead >= 2500`), the 7-segment display shows `0`. When the beam is interrupted (`analogRead < 2500`), the red LED turns on, the 7-segment display switches to `1`, and a two-tone alarm (`1200 Hz` / `600 Hz`) plays via the speaker/buzzer. Once the beam is restored, the green LED flashes with a two-tone confirmation chime (`523 Hz` / `784 Hz`).

## Components

| Component | Details / Value | Notes |
| :--- | :--- | :--- |
| Microcontroller | ESP32 Dev Board | Inferred from GPIO pinout & 12-bit ADC threshold (`TSHD = 2500`) <!-- TODO: exact board model --> |
| Light Sensor | LDR (Photoresistor) | Connected to `GPIO 34` (ADC1) <!-- TODO: voltage divider resistor value --> |
| Laser Emitter | Laser Diode Module | Driven from `GPIO 5` |
| Status Display | 7-Segment Display (1-digit) | <!-- TODO: common anode vs. common cathode & current-limiting resistor values --> |
| Indicator LEDs | 1x Red LED, 1x Green LED | <!-- TODO: series resistor values --> |
| Audio Output | Buzzer/speaker (driven with `tone()`) | Driven via `tone()` on `GPIO 17` |

## Wiring

Pin mapping extracted directly from [Laser_Detection_Code.ino](src/Laser_Detection_Code/Laser_Detection_Code.ino):

| Signal / Part | Code Identifier | ESP32 GPIO | Direction | Notes |
| :--- | :--- | :--- | :--- | :--- |
| LDR Sensor | `LDR` | `GPIO 34` | Input (Analog) | <!-- TODO: voltage divider schematic --> |
| Laser Module | `LSR` | `GPIO 5` | Output | Set `HIGH` in `setup()` |
| Red LED | `LED_R` | `GPIO 2` | Output | Active when beam is interrupted |
| Green LED | `LED_G` | `GPIO 19` | Output | Pulses when beam is restored |
| Speaker / Buzzer | `SPK` | `GPIO 17` | Output (`tone`) | Plays alert and restore tones |
| 7-Segment (a–g) | `sgmPins[7]` | `GPIO 32, 33, 25, 26, 14, 27, 13` | Output | Segment order `a, b, c, d, e, f, g` |

<!-- TODO: add full wiring diagram / schematic in docs/ -->

## How It Works

```mermaid
flowchart TD
    A["setup(): Enable Laser (GPIO 5 HIGH), configure GPIOs"] --> B["loop(): val = analogRead(GPIO 34)"]
    B --> C{"val < 2500 (TSHD)?"}
    C -- Yes --> D["LED_R HIGH, Display '1', Play 1200Hz/600Hz alarm, state = 1"]
    D --> B
    C -- No --> E{"state == 1?"}
    E -- Yes --> F["LED_R LOW, LED_G HIGH, Display '0', Play 523Hz/784Hz chime, state = 0"]
    F --> B
    E -- No --> G["LED_R LOW, Display '0'"]
    G --> B
```

- **Segment Encoding:** `numData[10][7]` maps digits `0–9` to the 7 segment pins (`0` = segment ON, `1` = segment OFF in the lookup table).
- **Threshold:** `TSHD = 2500` (ESP32 12-bit ADC range `0–4095`).

## Challenges and What I Learned

<!-- TODO: add notes on LDR ambient-light calibration and threshold tuning -->

## Results

- Detects laser beam interruption and restoration with visual (LED + 7-segment) and audio feedback.
<!-- TODO: add YouTube demo link and test notes -->

## How to Build / Run

1. Install **Arduino IDE** with the **ESP32** board package.
2. Open `src/Laser_Detection_Code/Laser_Detection_Code.ino`.
3. Select your ESP32 board and COM port, then click **Upload**.
4. *(Optional)* Open Serial Monitor at the configured baud rate to observe `val` readings if `Serial.begin(...)` is added. *(Note: `Laser_Detection_Code.ino` currently calls `Serial.println(val)` without `Serial.begin()` in `setup()`.)*

## Future Improvements

- Add `Serial.begin(115200);` in `setup()` so `Serial.println(val)` outputs calibration values cleanly.
- Replace blocking `delay()` calls with non-blocking `millis()` timing.
- Add auto-calibration for ambient light instead of a fixed `TSHD = 2500`.

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.
