# Working principle

1. The Arduino reads the DS18B20 temperature sensor.
2. The measured temperature is shown on the 16x2 LCD and printed to the Serial Monitor.
3. Below 40 °C, the display shows normal status and the relay output is enabled.
4. At 40 °C or above, the LCD displays a high-temperature warning.
5. At 45 °C or above, the controller latches a cutoff state and de-energizes the relay output.
6. The cutoff remains active until the temperature falls below 40 °C.
7. If the sensor is disconnected or returns an invalid reading, the controller disables the relay output and displays a sensor error.

## Hysteresis

The cutoff threshold is 45 °C and the reset threshold is 40 °C. Having separate thresholds prevents rapid switching when the measured temperature fluctuates near one value.

## Demonstration-only thresholds

These values are selected for a simple prototype demonstration. They are not EV battery operating limits, charger specifications, or certified protection settings.
