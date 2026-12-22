# EV Charging Safety System

An Arduino-based educational prototype for temperature monitoring and relay-based cutoff demonstration.

## Project website

A responsive **dark charcoal and violet** project website is available in [index.html](index.html).

To publish it with GitHub Pages:
1. Open the repository's **Settings**.
2. Select **Pages** in the left sidebar.
3. Under **Build and deployment**, choose **Deploy from a branch**.
4. Select branch **main** and folder **/ (root)**, then save.
5. Wait for GitHub Pages to publish the site. The Pages section will show the live website URL.

## Hardware concept

- Arduino Uno
- DS18B20 temperature sensor
- 16x2 LCD (parallel interface)
- 5V relay module
- Breadboard, jumper wires and USB cable

## Project files

- [Arduino sketch](EV_Charging_Safety.ino)
- [Circuit connections](Circuit_Diagram.md)
- [Working principle](Working_Principle.md)
- [Project website](index.html)

## Demonstration behaviour

- Below 40 °C: normal display state.
- At 40 °C or above: warning display.
- At 45 °C or above: relay output disabled.
- Reset after cooling below 40 °C.
- Invalid/disconnected sensor: relay output disabled.

The code assumes a DS18B20 sensor, a parallel 16-pin LCD and an active-LOW relay module. Verify the exact components and relay polarity before testing.

## Safety

This is an educational, low-voltage prototype—not a certified EV charging protection device. Do not connect it to an EV battery, vehicle charging port, or mains-powered charger. Use only an isolated low-voltage demonstration load under qualified supervision. The temperature values are demonstration settings, not validated battery safety limits.
