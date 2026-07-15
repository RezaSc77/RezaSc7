/**
 * @file StatusLed.h
 * @brief Non-blocking status LED patterns on PIN_STATUS_LED.
 *
 * Patterns:
 *   OFF        — LED off
 *   IDLE       — short heartbeat blip every 2 s (system armed)
 *   UNLOCKED   — solid on
 *   COOLDOWN   — slow blink (500 ms)
 *   ENROLLING  — fast blink (125 ms)
 *   ERROR_PAT  — double-flash burst
 */
#ifndef SMARTFACELOCK_STATUS_LED_H
#define SMARTFACELOCK_STATUS_LED_H

#include <Arduino.h>

class StatusLed {
public:
    enum class Pattern { OFF, IDLE, UNLOCKED, COOLDOWN, ENROLLING, ERROR_PAT };

    void begin();
    void setPattern(Pattern p);
    void update();   ///< Call every loop iteration.

private:
    void write(bool on);

    Pattern       _pattern = Pattern::OFF;
    unsigned long _lastToggle = 0;
    bool          _on = false;
    uint8_t       _phase = 0;
};

#endif // SMARTFACELOCK_STATUS_LED_H
