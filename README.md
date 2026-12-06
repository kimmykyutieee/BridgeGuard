# BridgeGuard: An ESP32-Based Automatic Flood Gate and Alarm System for Bridges

BridgeGuard is a small prototype that monitors a river's water level and automatically closes a bridge gate and sounds an alarm when the water rises to a dangerous level. It is built with an ESP32, a water level sensor, a servo motor, and a buzzer.

## Features

- Continuous water level monitoring
- Automatic gate closing using a servo motor
- Buzzer and LED alarm warning vehicles not to cross
- Hysteresis (separate close and reopen levels) to prevent the gate from flickering when the water hovers near the threshold
- Gate reopens automatically when the water level drops

## How It Works

1. The water level sensor sends an analog reading to the ESP32.
2. The ESP32 averages several readings to reduce noise.
3. If the reading goes above `LEVEL_CLOSE`, the servo turns to close the gate and the buzzer and LED start beeping and blinking.
4. When the reading drops below `LEVEL_OPEN`, the gate reopens and the alarm stops.

## Components

| Component | Quantity |
|---|---|
| ESP32 Dev Module | 1 |
| Water level sensor | 1 |
| Servo motor (SG90 or MG996R) | 1 |
| Active buzzer | 1 |
| Red LED (optional) | 1 |
| 220Ω resistor (for the LED) | 1 |
| Breadboard | 1 |
| Jumper wires | As needed |
| 5V power supply (recommended for the servo) | 1 |

## Wiring

| Part | Part Pin | ESP32 Pin |
|---|---|---|
| Water sensor | Signal (S) | GPIO 34 |
| Water sensor | VCC (+) | 3V3 |
| Water sensor | GND (-) | GND |
| Servo | Signal | GPIO 18 |
| Servo | Power (red) | 5V / VIN |
| Servo | Ground (brown/black) | GND |
| Buzzer | (+) | GPIO 19 |
| Buzzer | (-) | GND |
| LED (optional) | Anode (+) through 220Ω resistor | GPIO 21 |
| LED (optional) | Cathode (-) | GND |

> All grounds must be connected together. If the servo causes the ESP32 to reset or jitter, power the servo from a separate 5V supply and share the ground with the ESP32.

## Software Requirements

- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- ESP32 board package by Espressif Systems
- ESP32Servo library

## Setup

1. Install Arduino IDE.
2. Add the ESP32 board package:
   - Go to **File > Preferences**.
   - Add this URL to "Additional boards manager URLs":
     `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   - Go to **Tools > Board > Boards Manager**, search for **esp32**, and install it.
3. Install the **ESP32Servo** library from **Sketch > Include Library > Manage Libraries**.
4. Select **Tools > Board > ESP32 Dev Module** and choose your COM port.
5. Open `flood_bridge_gate.ino` and click **Upload**.

## Calibration

Every sensor reads a little differently, so set the thresholds for your setup:

1. Open the Serial Monitor at **115200** baud.
2. Note the readings when the sensor is dry, half submerged, and at the depth where the gate should close.
3. Edit these values in the code:

```cpp
const int LEVEL_CLOSE = 1800;  // above this value, close the gate
const int LEVEL_OPEN  = 1500;  // below this value, reopen the gate
```

4. Adjust the gate angles to match your gate arm:

```cpp
const int GATE_OPEN_ANGLE   = 0;
const int GATE_CLOSED_ANGLE = 90;
```

## Tips

- Resistive water sensors corrode if left submerged. Keep only the tip in the water.
- An SG90 servo can only lift a very light gate arm. Use an MG996R for heavier arms.
- Keep the ESP32 and wiring dry.

## Possible Improvements

- Add a warning stage with a lower water level that triggers only the alarm
- Add Wi-Fi monitoring through a web page or phone app
- Send SMS or notification alerts
- Use a waterproof ultrasonic sensor for more reliable readings

## Project Structure

```
BridgeGuard/
├── flood_bridge_gate.ino
└── README.md
```

## Author

[Your Name]
[Your School / Course]

## License

This project is for educational purposes.
