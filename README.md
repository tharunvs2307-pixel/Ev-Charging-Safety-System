# EV Charging Safety System

An Arduino-based educational prototype that monitors temperature and switches a low-voltage test load off when the measured temperature reaches a configured safety threshold.

## Project overview

The prototype uses:
- Arduino Uno
- DS18B20 temperature sensor
- 16x2 LCD (parallel interface)
- 5V relay module
- Breadboard and jumper wires
- USB cable for programming and Arduino power

**Important:** This is a classroom/hackathon prototype, not a certified EV charger protection device. Do not connect it to an EV battery, vehicle charging port, or mains-powered charger. Demonstrate relay switching only with an isolated, low-voltage test load under supervision.

## Features

- Displays live temperature on the LCD.
- Shows a warning at 40 °C.
- De-energizes the relay at 45 °C or above.
- Restores the relay only after the temperature falls below 40 °C.
- Defaults to cutoff if the temperature sensor is disconnected or reports an invalid reading.

## Arduino libraries

Install these from Arduino IDE Library Manager:
1. OneWire
2. DallasTemperature

## Files

- `EV_Charging_Safety.ino` — Arduino sketch.
- `Circuit_Diagram.md` — pin mapping and wiring notes.
- `Working_Principle.md` — operating sequence and threshold explanation.

## Before powering the circuit

1. Confirm the relay module's input polarity from its datasheet.
2. Confirm the LCD pin order and whether it has an I2C backpack. The sketch in this repository uses a parallel 16-pin LCD.
3. Check all wiring with power disconnected.
4. Test using only a safe, isolated low-voltage load.

## Configuration

The sketch assumes an active-LOW relay module. If your module is active-HIGH, change `RELAY_ON` and `RELAY_OFF` in the sketch after checking its documentation.

The 40 °C warning and 45 °C cutoff values are demonstration settings only. They are not validated EV battery safety limits.
