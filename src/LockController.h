/**
 * @file LockController.h
 * @brief Relay-driven lock state machine: unlock pulse, cooldown and
 *        anti-repeat handling. Fully non-blocking (millis()-based).
 */
#ifndef SMARTFACELOCK_LOCK_CONTROLLER_H
#define SMARTFACELOCK_LOCK_CONTROLLER_H

#include <Arduino.h>

class LockController {
public:
    enum class State {
        LOCKED,    ///< Relay off, ready to accept an unlock
        UNLOCKED,  ///< Relay on, door open window running
        COOLDOWN   ///< Relay off again, recognition ignored
    };

    void begin();

    /** Advance the state machine. Call every loop iteration. */
    void update();

    /**
     * Request an unlock (face match or exit button).
     * Ignored while UNLOCKED or in COOLDOWN.
     * @return true if the unlock was accepted.
     */
    bool requestUnlock(const String &who);

    /**
     * Anti-repeat gate for face-triggered unlocks: a new face unlock is
     * only accepted after the frame has been face-free for
     * ANTI_REPEAT_CLEAR_FRAMES consecutive frames since the last
     * face-triggered unlock. The exit button bypasses this gate.
     */
    bool faceUnlockAllowed() const { return _faceCleared; }

    /** Feed per-frame face presence so the anti-repeat gate can re-arm. */
    void reportFacePresence(bool facePresent);

    State state() const { return _state; }
    bool isLocked() const { return _state == State::LOCKED; }

private:
    void setRelay(bool energized);

    State         _state = State::LOCKED;
    unsigned long _stateSince = 0;
    bool          _faceCleared = true;   ///< anti-repeat gate armed?
    uint8_t       _clearFrames = 0;      ///< consecutive face-free frames
};

#endif // SMARTFACELOCK_LOCK_CONTROLLER_H
