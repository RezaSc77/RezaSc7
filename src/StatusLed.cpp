#include "StatusLed.h"
#include "config.h"

void StatusLed::begin() {
    pinMode(PIN_STATUS_LED, OUTPUT);
    write(false);
}

void StatusLed::setPattern(Pattern p) {
    if (_pattern == p) {
        return;
    }
    _pattern = p;
    _phase = 0;
    _lastToggle = millis();
    write(p == Pattern::UNLOCKED);   // solid patterns take effect at once
}

void StatusLed::update() {
    const unsigned long now = millis();
    const unsigned long elapsed = now - _lastToggle;

    switch (_pattern) {
    case Pattern::OFF:
        if (_on) write(false);
        break;

    case Pattern::UNLOCKED:
        if (!_on) write(true);
        break;

    case Pattern::IDLE:
        // 60 ms blip every 2 s
        if (_on && elapsed >= 60) {
            write(false);
            _lastToggle = now;
        } else if (!_on && elapsed >= 1940) {
            write(true);
            _lastToggle = now;
        }
        break;

    case Pattern::COOLDOWN:
        if (elapsed >= 500) {
            write(!_on);
            _lastToggle = now;
        }
        break;

    case Pattern::ENROLLING:
        if (elapsed >= 125) {
            write(!_on);
            _lastToggle = now;
        }
        break;

    case Pattern::ERROR_PAT:
        // on-off-on-off then a long pause: 100/100/100/700 ms
        if (elapsed >= (_phase == 3 ? 700UL : 100UL)) {
            _phase = (_phase + 1) % 4;
            write(_phase == 0 || _phase == 2);
            _lastToggle = now;
        }
        break;
    }
}

void StatusLed::write(bool on) {
    _on = on;
    digitalWrite(PIN_STATUS_LED, on ? HIGH : LOW);
}
