/**
 * SmartFaceLock — face-recognition door lock for the AI Thinker ESP32-CAM.
 *
 * Modules:
 *   CameraModule    — OV2640 setup and frame capture
 *   FaceRecognizer  — ESP-Face detection/recognition + flash enrollment
 *   LockController  — relay state machine (3 s unlock, 5 s cooldown,
 *                     anti-repeat gate)
 *   ExitButton      — debounced request-to-exit input
 *   StatusLed       — non-blocking LED patterns
 *   SerialConsole   — enrollment management over USB serial
 *
 * Pins and timings: include/config.h.  Wiring: docs/WIRING.md.
 */
#include <Arduino.h>

#include "config.h"
#include "CameraModule.h"
#include "FaceRecognizer.h"
#include "LockController.h"
#include "ExitButton.h"
#include "StatusLed.h"
#include "SerialConsole.h"

static CameraModule   camera;
static FaceRecognizer recognizer;
static LockController lock;
static ExitButton     exitButton;
static StatusLed      led;
static SerialConsole  console(recognizer, lock);

static bool cameraOk = false;

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(100);
    Serial.println();
    Serial.println("=== SmartFaceLock ===");

    led.begin();
    lock.begin();
    exitButton.begin();

    if (!psramFound()) {
        Serial.println("[SYS] WARNING: PSRAM not found — recognition needs it");
    }

    cameraOk = camera.begin();
    if (cameraOk) {
        recognizer.begin();
        led.setPattern(StatusLed::Pattern::IDLE);
        Serial.println("[SYS] ready — type 'help' for console commands");
    } else {
        led.setPattern(StatusLed::Pattern::ERROR_PAT);
        Serial.println("[SYS] camera init FAILED — exit button still works");
    }
}

static void updateLedForState() {
    if (!cameraOk) {
        led.setPattern(StatusLed::Pattern::ERROR_PAT);
        return;
    }
    if (recognizer.isEnrolling()) {
        led.setPattern(StatusLed::Pattern::ENROLLING);
        return;
    }
    switch (lock.state()) {
    case LockController::State::UNLOCKED:
        led.setPattern(StatusLed::Pattern::UNLOCKED);
        break;
    case LockController::State::COOLDOWN:
        led.setPattern(StatusLed::Pattern::COOLDOWN);
        break;
    case LockController::State::LOCKED:
    default:
        led.setPattern(StatusLed::Pattern::IDLE);
        break;
    }
}

void loop() {
    console.update();
    lock.update();

    // Request-to-exit always works, bypassing recognition and anti-repeat
    // (but still honouring the unlock window / cooldown in the lock FSM).
    if (exitButton.pressed()) {
        Serial.println("[SYS] exit button pressed");
        lock.requestUnlock("exit button");
    }

    // Run recognition only when a face unlock could actually be accepted,
    // or while enrolling. Skipping frames during the open window and
    // cooldown keeps the loop responsive for the button.
    if (cameraOk && (recognizer.isEnrolling() ||
                     lock.isLocked() || !lock.faceUnlockAllowed())) {
        camera_fb_t *fb = camera.capture();
        if (fb != nullptr) {
            String name;
            const FaceResult res = recognizer.processFrame(fb, name);
            camera.release(fb);

            lock.reportFacePresence(res == FaceResult::MATCH ||
                                    res == FaceResult::UNKNOWN_FACE ||
                                    res == FaceResult::ENROLL_SAMPLE ||
                                    res == FaceResult::ENROLL_DONE);

            if (res == FaceResult::MATCH) {
                if (lock.faceUnlockAllowed()) {
                    if (lock.requestUnlock(name)) {
                        Serial.printf("[SYS] access granted: %s\n", name.c_str());
                    }
                }
                // else: anti-repeat — same presence already used its unlock
            } else if (res == FaceResult::UNKNOWN_FACE && lock.isLocked()) {
                Serial.println("[SYS] unknown face — access denied");
            }
        } else {
            Serial.println("[SYS] frame capture failed");
        }
    }

    updateLedForState();
    led.update();
}
