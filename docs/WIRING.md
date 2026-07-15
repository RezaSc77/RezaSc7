# SmartFaceLock — Wiring Guide

Target board: **AI Thinker ESP32-CAM** (OV2640 + 4 MB PSRAM).

## Overview

```
                        +--------------------------+
                        |      AI Thinker          |
                        |      ESP32-CAM           |
                        |                          |
   5V  ●────────────────● 5V                GPIO13 ●──────────► IN  (Relay module)
   GND ●────────────────● GND                      |            VCC ◄─ 5V
                        |                   GPIO14 ●──[BUTTON]──► GND
                        |                          |
                        |                   GPIO15 ●──[220Ω]──►|──► GND
                        |                          |          (LED)
     (flash mode only)  |                          |
        GPIO0 ●──jumper─● GND                      |
                        +--------------------------+

   Relay contacts:  COM ──► lock/strike supply (+)
                    NO  ──► electric strike / solenoid (+)
                    (strike -) ──► lock/strike supply (-)
```

## Pin assignment

| Signal | ESP32-CAM pin | Direction | Notes |
|--------|--------------|-----------|-------|
| Relay IN | **GPIO13** | Output | Drives the relay module. Active-HIGH by default; set `RELAY_ACTIVE_LOW 1` in `include/config.h` for opto-isolated boards that trigger on LOW. |
| Exit button | **GPIO14** | Input (pull-up) | Button between GPIO14 and GND. Internal pull-up enabled — no external resistor needed. Debounced in firmware (40 ms). |
| Status LED | **GPIO15** | Output | GPIO15 → 220 Ω resistor → LED anode; LED cathode → GND. |
| Camera | GPIO0, 5, 18, 19, 21–27, 32, 34–36, 39 | — | Fixed by the board layout; already routed to the OV2640. |
| UART | U0TXD (GPIO1), U0RXD (GPIO3) | — | Flashing + serial console via USB-TTL adapter. |

> **Why GPIO13/14/15?** They belong to the (unused) SD-card interface, so
> they are free as long as no SD card is inserted. Do **not** use an SD card
> together with this firmware.
>
> GPIO13/14/15 are strapping-adjacent/bootstrap-safe here: GPIO15 affects
> boot log verbosity only, and GPIO14/13 have no boot constraints. GPIO15
> has a weak internal pull-up at reset — the 220 Ω + LED load is fine.

## Power

- Supply **5 V, at least 2 A**, into the `5V` pin. Camera + Wi-Fi peaks
  brown out weak USB ports and cause random resets.
- The relay module and the ESP32-CAM must share **GND**.
- Power the lock/strike from its **own supply** through the relay contacts
  (COM/NO). Never drive a solenoid directly from a GPIO or from the board's
  5 V rail.
- Put a **flyback diode** (e.g. 1N4007) across a DC strike/solenoid coil if
  your relay module doesn't include contact protection.

## Relay connection (fail-secure strike shown)

| Relay terminal | Connect to |
|----------------|-----------|
| VCC | 5 V |
| GND | GND (shared with ESP32-CAM) |
| IN | GPIO13 |
| COM | + of the 12 V lock supply |
| NO | + of the electric strike |
| — | Strike − to lock supply − |

With a **fail-secure** strike on the NO contact, the door stays locked when
the system is dead, and unlocks only during the 3 s pulse. Use the NC
contact instead for fail-safe (maglock) hardware — and mind local fire code.

## Exit button

Any momentary NO push button:

```
GPIO14 ────● button ●──── GND
```

Firmware enables the internal pull-up and triggers once per debounced press.
For long cable runs (> 1 m), add a 100 nF capacitor from GPIO14 to GND near
the board to suppress noise.

## Status LED

```
GPIO15 ──[220 Ω]──►|── GND
                  LED
```

Patterns are documented in the README (idle blip, solid = unlocked,
slow blink = cooldown, fast blink = enrolling, double-flash = camera error).

## Flashing (USB-TTL adapter, 3.3 V logic)

| USB-TTL | ESP32-CAM |
|---------|-----------|
| TX | U0RXD (GPIO3) |
| RX | U0TXD (GPIO1) |
| GND | GND |
| 5 V | 5V |

1. Jumper **GPIO0 → GND**.
2. Power-cycle (or press RESET) — the board enters download mode.
3. `pio run -t upload`
4. Remove the jumper, press RESET; `pio device monitor` at 115200 baud.

## Bill of materials

| Qty | Part |
|-----|------|
| 1 | AI Thinker ESP32-CAM |
| 1 | 1-channel 5 V relay module |
| 1 | Momentary push button (NO) |
| 1 | LED (any colour) + 220 Ω resistor |
| 1 | 5 V ≥ 2 A power supply |
| 1 | 12 V electric strike/solenoid + 12 V supply (per your door hardware) |
| 1 | 1N4007 diode (flyback, if not on the relay board) |
| 1 | USB-TTL adapter (CP2102/CH340, 3.3 V logic) |
