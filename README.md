# SmartFaceLock

Face-recognition door lock firmware for the **AI Thinker ESP32-CAM**, built
with **PlatformIO**. Recognised faces trigger a relay that opens the door for
3 seconds; a request-to-exit button unlocks from the inside; a status LED
shows the system state at a glance. All recognition runs **on the device** —
no cloud, no Wi‑Fi required.

## Features

- **On-device face detection + recognition** (ESP-Face / MTMN, bundled with
  Arduino-ESP32 core 1.0.6). Enrolled faces are stored in flash and survive
  reboots.
- **Relay control on GPIO13** — 3 s unlock pulse.
- **5 s cooldown** after every relock before the next unlock is accepted.
- **Anti-repeat** — the face that unlocked the door must leave the frame
  before it can unlock again, so one person standing in view can't re-fire
  the relay forever. The exit button bypasses this gate.
- **Request-to-exit button on GPIO14** (debounced, active LOW).
- **Status LED on GPIO15** — heartbeat / solid / blink patterns per state.
- **Serial console** for enrollment management (no app needed).
- **Clean modular architecture** — each concern in its own class.

## Project layout

```
SmartFaceLock/
├── platformio.ini          PlatformIO project (espressif32@3.5.0 pinned)
├── include/
│   └── config.h            All pins & timings in one place
├── src/
│   ├── main.cpp            Wiring of the modules + main loop
│   ├── CameraModule.*      OV2640 init and frame capture
│   ├── FaceRecognizer.*    Detection, recognition, flash enrollment
│   ├── LockController.*    Relay FSM: unlock → cooldown → locked, anti-repeat
│   ├── ExitButton.*        Debounced request-to-exit input
│   ├── StatusLed.*         Non-blocking LED patterns
│   └── SerialConsole.*     Serial command interface
├── docs/
│   └── WIRING.md           Full wiring guide + schematic
├── CHANGELOG.md
└── LICENSE                 MIT
```

## Hardware

| Item | Notes |
|------|-------|
| AI Thinker ESP32-CAM | OV2640 camera, 4 MB PSRAM (required) |
| Relay module (1-channel) | Drives the strike/lock. IN → **GPIO13** |
| Momentary push button | Request-to-exit. **GPIO14** → button → GND |
| LED + 220 Ω resistor | Status. **GPIO15** → resistor → LED → GND |
| 5 V / ≥2 A power supply | The ESP32-CAM browns out on weak USB power |
| USB-TTL adapter (3.3 V logic) | For flashing and the serial console |

Full details, pin table and flashing jumper: **[docs/WIRING.md](docs/WIRING.md)**.

## Build & flash

```bash
# 1. Install PlatformIO (once)
pip install platformio

# 2. Build
pio run

# 3. Flash (GPIO0 to GND during power-up = download mode, then release)
pio run -t upload

# 4. Serial console
pio device monitor
```

> The platform is intentionally pinned to `espressif32@3.5.0`
> (Arduino core 1.0.6) — the last core that ships the ESP-Face
> recognition libraries. Do not upgrade it without porting
> `FaceRecognizer` to ESP-DL.

## Usage

### Enrolling a face

1. Open the serial monitor at 115200 baud.
2. Type `enroll alice` (any name up to ~15 chars).
3. Look straight at the camera. The LED blinks fast while enrolling; the
   console counts down 5 samples. When it prints *enrolled*, the face is
   stored in flash.

### Serial commands

| Command | Effect |
|---------|--------|
| `enroll <name>` | Enroll the next face seen under `<name>` |
| `cancel` | Abort an in-progress enrollment |
| `list` | Print all enrolled faces |
| `delete <name>` | Remove one enrolled face |
| `wipe` | Remove **all** enrolled faces |
| `status` | Print lock state + face count |
| `help` | Command list |

### Status LED patterns

| Pattern | Meaning |
|---------|---------|
| Short blip every 2 s | Idle / armed |
| Solid on | Door unlocked (3 s window) |
| Slow blink (0.5 s) | Cooldown (5 s) |
| Fast blink | Enrollment in progress |
| Double-flash burst | Camera error |

### Lock behaviour

```
face match ──► UNLOCKED (relay on, 3 s) ──► COOLDOWN (5 s) ──► LOCKED
                   ▲                                              │
                   └────────────── exit button ───────────────────┘
```

- While UNLOCKED or in COOLDOWN, every unlock request is ignored.
- After a face unlock, that face must leave the frame
  (`ANTI_REPEAT_CLEAR_FRAMES` consecutive face-free frames) before a face
  can unlock again.
- The exit button bypasses recognition and anti-repeat but still respects
  the FSM (it can't retrigger during the open window / cooldown).

## Configuration

Everything tunable is in [`include/config.h`](include/config.h):
pins, unlock/cooldown durations, anti-repeat frame count, ID slots,
enrollment sample count, and the relay polarity (`RELAY_ACTIVE_LOW`).

## Security note

MTMN face recognition on a microcontroller is a convenience feature, not a
high-security access control system: it can be defeated with a photograph
and has a non-zero false-accept rate. Use it for interior doors, maker
spaces, demos — not as the only lock on anything valuable.

## License

MIT — see [LICENSE](LICENSE).
