# Circuit and wiring notes

This pin map is for an Arduino Uno, a DS18B20 sensor, a 16x2 LCD using the parallel interface, and a 5V relay module.

## Arduino pin map

| Part | Pin / terminal | Connect to |
|---|---|---|
| DS18B20 | VDD | Arduino 5V |
| DS18B20 | GND | Arduino GND |
| DS18B20 | DATA | Arduino D2 |
| Pull-up resistor | One end | DS18B20 DATA / D2 |
| Pull-up resistor | Other end | Arduino 5V |
| Relay module | VCC | Arduino 5V (only if supported by module) |
| Relay module | GND | Arduino GND |
| Relay module | IN | Arduino D8 |
| LCD | VSS | GND |
| LCD | VDD | 5V |
| LCD | VO | Wiper of 10k contrast potentiometer |
| LCD | RS | D12 |
| LCD | RW | GND |
| LCD | E | D11 |
| LCD | D4 | D5 |
| LCD | D5 | D4 |
| LCD | D6 | D3 |
| LCD | D7 | D7 |
| LCD | A / LED+ | 5V through suitable current limiting, if required by module |
| LCD | K / LED- | GND |

## Important notes

- Use a 4.7 kΩ pull-up resistor between the DS18B20 DATA line and 5V.
- The LCD mapping above assumes a standard parallel 16-pin LCD, not an I2C LCD backpack.
- Many LCD modules need a 10 kΩ potentiometer for contrast adjustment.
- Relay input polarity varies. The sketch assumes an active-LOW module; verify before connecting a test load.
- Do not connect mains voltage, an EV battery, or a real EV charger to this prototype. Use only an isolated low-voltage demonstration load and qualified supervision.
- Disconnect USB/power before changing wiring.
