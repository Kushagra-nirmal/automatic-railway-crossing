# Safe tabletop test procedure

1. Keep the model off any real track/road and remove both servo arms. Inspect wiring for shorts. Power the ESP32 from USB and servos from a separate regulated 5 V supply with common ground.
2. Open the serial monitor at 115200 baud. Confirm boot message and sensor polarity. With no object present, note each input state; move a dark/reflective target in front of one sensor at a time. Change the polarity booleans in `config.h` if the active state is not what the code expects.
3. With servo arms still off, trigger A. Confirm both servo shafts move toward the configured closed angles and buzzer sounds. Wait for the passage timeout; confirm the buzzer flashes and the controller stays in fault/closed-command state. Reset only after inspection.
4. Reboot and simulate a passage: hold A active, then B active, then clear both; repeat with B first. Both sequences should close, wait until both are clear continuously, then open. Repeat several times before fitting arms.
5. Fit lightweight arms with the model still isolated. Adjust each open/closed angle in small increments so the servo never binds or hits a stop. Do not force stalled servos. Watch for ESP32 resets; improve the separate servo supply/wiring if they occur.
6. Only after local behavior is understood, configure Wi-Fi and the optional email webhook. Test the fault path intentionally on the model and verify receipt. Wi-Fi loss prevents delivery; control behavior is local.

This test checks a demonstration only. It does not validate train detection, real gate safety, obstacle protection, fault tolerance or any railway application.
