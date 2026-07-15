/**
 * @file ExitButton.h
 * @brief Debounced request-to-exit button (active LOW, internal pull-up).
 */
#ifndef SMARTFACELOCK_EXIT_BUTTON_H
#define SMARTFACELOCK_EXIT_BUTTON_H

#include <Arduino.h>

class ExitButton {
public:
    void begin();

    /**
     * Poll the button. Call every loop iteration.
     * @return true exactly once per debounced press (on the falling edge).
     */
    bool pressed();

private:
    static constexpr unsigned long DEBOUNCE_MS = 40;

    bool          _stableLevel = true;   // pull-up: HIGH = released
    bool          _lastReading = true;
    unsigned long _lastChange = 0;
};

#endif // SMARTFACELOCK_EXIT_BUTTON_H
