# Prompt for Antigravity

Open this project folder as the workspace, then paste this into Antigravity's agent:

```text
Review this existing ESP32 DevKit V1 tabletop crossing prototype. Read README.md, docs/wiring.md, docs/testing.md, config.h, and Automatic-Railway-Crossing.ino before proposing edits.

Keep it an educational tabletop model only. Never describe or adapt it as railway-safe or suitable for a real railway/road. Preserve the GPIO assignments (FC-51 OUT: 34/35, SG90 signals: 18/19, active buzzer: 25) unless I explicitly request a change. Preserve configurable active-low/active-high sensor polarity and the non-blocking servo/state-machine behavior. Keep SMS out until I have GSM hardware. Email uses optional IFTTT Webhooks and must remain disabled until I provide the details and a valid TLS CA certificate.

Before editing, explain the issue and list the files you plan to change. Do not run destructive commands, delete files, expose secrets, or replace Wi-Fi/webhook placeholders with guessed values. Do not claim gate movement is verified: there is no position feedback. Do not claim the two sensors can reliably detect every train configuration. After changes, summarize them and tell me which build command or IDE steps to run. Do not upload firmware or control hardware.
```

In Antigravity, choose **Open Folder** and select this project directory. Review the proposed changes before accepting them. For initial compiling and uploading, follow the Arduino IDE or PlatformIO instructions in [README.md](README.md); Antigravity edits the files, while those tools build and upload firmware.
