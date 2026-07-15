# Changelog

All notable changes to SmartFaceLock are documented in this file.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and the project adheres to [Semantic Versioning](https://semver.org/).

## [1.0.0] - 2026-07-15

### Added
- Initial release for the AI Thinker ESP32-CAM (PlatformIO,
  `espressif32@3.5.0` / Arduino core 1.0.6).
- On-device face detection and recognition (ESP-Face MTMN + FRMN) with
  enrollment persisted to flash across reboots.
- `LockController`: non-blocking relay state machine on GPIO13 —
  3 s unlock pulse, 5 s cooldown, anti-repeat gate that requires the face
  to leave the frame before the next face-triggered unlock.
- `ExitButton`: debounced request-to-exit input on GPIO14 (bypasses
  recognition and anti-repeat).
- `StatusLed`: non-blocking status patterns on GPIO15 (idle heartbeat,
  solid unlocked, cooldown blink, enrollment blink, error burst).
- `SerialConsole`: `enroll`, `cancel`, `list`, `delete`, `wipe`, `status`,
  `help` commands at 115200 baud.
- Documentation: README, full wiring guide (`docs/WIRING.md`), MIT license,
  this changelog.
