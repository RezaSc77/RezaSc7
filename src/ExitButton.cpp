#include "ExitButton.h"
#include "config.h"

void ExitButton::begin() {
    pinMode(PIN_EXIT_BUTTON, INPUT_PULLUP);
    _stableLevel = digitalRead(PIN_EXIT_BUTTON);
    _lastReading = _stableLevel;
    _lastChange = millis();
}

bool ExitButton::pressed() {
    const bool reading = digitalRead(PIN_EXIT_BUTTON);
    const unsigned long now = millis();

    if (reading != _lastReading) {
        _lastChange = now;
        _lastReading = reading;
    }

    if ((now - _lastChange) >= DEBOUNCE_MS && reading != _stableLevel) {
        _stableLevel = reading;
        if (_stableLevel == LOW) {   // falling edge = press
            return true;
        }
    }
    return false;
}
