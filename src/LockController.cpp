#include "LockController.h"
#include "config.h"

void LockController::begin() {
    pinMode(PIN_RELAY, OUTPUT);
    setRelay(false);
    _state = State::LOCKED;
    _stateSince = millis();
}

void LockController::update() {
    const unsigned long now = millis();

    switch (_state) {
    case State::UNLOCKED:
        if (now - _stateSince >= UNLOCK_DURATION_MS) {
            setRelay(false);
            _state = State::COOLDOWN;
            _stateSince = now;
            Serial.println("[LOCK] relocked — cooldown started");
        }
        break;

    case State::COOLDOWN:
        if (now - _stateSince >= COOLDOWN_DURATION_MS) {
            _state = State::LOCKED;
            _stateSince = now;
            Serial.println("[LOCK] cooldown over — ready");
        }
        break;

    case State::LOCKED:
    default:
        break;
    }
}

bool LockController::requestUnlock(const String &who) {
    if (_state != State::LOCKED) {
        return false;   // busy: open window or cooldown running
    }
    setRelay(true);
    _state = State::UNLOCKED;
    _stateSince = millis();
    Serial.printf("[LOCK] unlocked for %lu ms (%s)\n",
                  UNLOCK_DURATION_MS, who.c_str());
    return true;
}

void LockController::reportFacePresence(bool facePresent) {
    if (facePresent) {
        _clearFrames = 0;
        return;
    }
    if (!_faceCleared) {
        if (++_clearFrames >= ANTI_REPEAT_CLEAR_FRAMES) {
            _faceCleared = true;
            Serial.println("[LOCK] anti-repeat re-armed (face left frame)");
        }
    }
}

void LockController::setRelay(bool energized) {
#if RELAY_ACTIVE_LOW
    digitalWrite(PIN_RELAY, energized ? LOW : HIGH);
#else
    digitalWrite(PIN_RELAY, energized ? HIGH : LOW);
#endif
    if (energized) {
        // A face-triggered unlock disarms the anti-repeat gate; it
        // re-arms once the face leaves the frame (reportFacePresence).
        _faceCleared = false;
        _clearFrames = 0;
    }
}
