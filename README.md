# ESP32 level crossing tabletop prototype

This is an educational tabletop model for an ESP32 DevKit V1, two FC-51 sensors, two SG90 servos and an active buzzer. **It is not railway-safe and must never control a real crossing, railway, road or people.** It has no gate position feedback, train speed/direction sensing, redundancy, emergency system or certified fail-safe design. Two simple IR sensors can miss a train or report false detections.

## Open and build

Open this folder in Google Antigravity. Keep the project in its own folder and review proposed changes before accepting them. Antigravity is the editor; use Arduino IDE 2 or PlatformIO to compile and upload.

**Arduino IDE 2:** install Espressif's `esp32` board package and the `ESP32Servo` library. Open `Automatic-Railway-Crossing.ino`, select **ESP32 Dev Module**, choose the serial port, then upload. The `config.h` file must stay next to the `.ino` file.

**PlatformIO:** open the project folder containing `platformio.ini`, build/upload the `esp32dev` environment, then open the serial monitor at 115200 baud. Dependencies are declared in `platformio.ini`.

## Before power-on

1. Read [docs/wiring.md](docs/wiring.md) and [docs/testing.md](docs/testing.md).
2. Edit `config.h`: Wi-Fi credentials, sensor polarity, and safe servo angles. Keep email off until its setup is complete.
3. Test servos with their arms disconnected, then fit the lightweight tabletop barriers only after confirming direction and travel.
4. Verify the FC-51 OUT levels with the serial monitor and set `SENSOR_A_ACTIVE_LOW` / `SENSOR_B_ACTIVE_LOW` accordingly.

## Operation

Either sensor can trigger closure. The sketch waits for both sensors to be seen, then for both to remain clear for the confirmation interval before opening. A timeout latches a fault, leaves the gates commanded closed, and flashes the buzzer. A reset is needed after checking the model. This simple sequence assumes a single train/object crosses continuously; it cannot reliably handle gaps between cars, multiple trains, stopping, sensor blind spots or failed hardware.

## Email faults over Wi-Fi

Email is optional and disabled by default. The example uses IFTTT Webhooks: create an applet that receives the `crossing_fault` webhook event and sends an email. Put the network name/password, event name and secret webhook key in `config.h`; keep that key private. To enable it, also set a valid root CA certificate for `maker.ifttt.com` in `IFTTT_ROOT_CA` and then set `EMAIL_ALERTS_ENABLED` to `1`. TLS certificate validation stays on. Do not use an empty or unverified certificate. The current sketch sends an email attempt for a latched sensor-sequence fault only; it cannot email while Wi-Fi is unavailable, and it cannot detect a servo jam without feedback hardware. Confirm delivery on your own network before relying on the notification in the demo.

SMS is not implemented because there is no GSM module. Add it only as a later, separately tested feature; Wi-Fi email is not a substitute for railway signaling.
