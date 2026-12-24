# Tabletop prototype wiring

Disconnect USB and external supplies while wiring. **Do not power either SG90 from the ESP32 3V3 pin.** Use a regulated 5 V supply rated for both servos' startup/stall current (a supply with at least 1 A capacity is a practical starting point; more may be needed). Join the supply ground to ESP32 GND. Keep servo power wiring short and add a bulk capacitor (for example 470–1000 µF, voltage rating at least 6.3 V) across the external 5 V and GND near the servos.

| Part | Pin | Connect to |
|---|---|---|
| FC-51 A | VCC | ESP32 3V3 |
| FC-51 A | GND | ESP32 GND |
| FC-51 A | OUT | GPIO 34 |
| FC-51 B | VCC | ESP32 3V3 |
| FC-51 B | GND | ESP32 GND |
| FC-51 B | OUT | GPIO 35 |
| SG90 A | signal (orange/yellow) | GPIO 18 |
| SG90 A | +5 V (red) | External regulated 5 V |
| SG90 A | ground (brown/black) | Common GND |
| SG90 B | signal (orange/yellow) | GPIO 19 |
| SG90 B | +5 V (red) | External regulated 5 V |
| SG90 B | ground (brown/black) | Common GND |
| Active buzzer | control + | GPIO 25, only if its current is within the ESP32 GPIO rating |
| Active buzzer | ground − | ESP32 GND |

If the buzzer draws more than a GPIO can safely supply, use a transistor driver and a suitable supply; do not connect an unknown high-current buzzer directly. Confirm buzzer polarity and its rated voltage. FC-51 modules vary; powering from 3V3 is intended to keep OUT ESP32-safe, but confirm the sensor works at 3V3. Do not feed 5 V logic into GPIO34/35. These pins are input-only and have no internal pull resistors, so use a sensor module output that actively drives both logic levels.

Place the two sensors on opposite sides of the model crossing along the same track line, aligned to detect the train reliably. A and B names are arbitrary; either can detect first. Adjust their potentiometers. Keep sunlight and reflective surfaces away during tests. Their exact position and the debounce/passage timing need adjustment for the physical model.

The servos must use an external supply, with grounds shared. GPIO signals connect to the ESP32, not to the servo's red lead. Servo angles are in `config.h`; opposite physical gate geometry may require different open/closed angles. No position feedback is wired, so software only knows the commanded angle.
