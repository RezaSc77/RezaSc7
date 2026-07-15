#include "SerialConsole.h"
#include "FaceRecognizer.h"
#include "LockController.h"

void SerialConsole::update() {
    while (Serial.available() > 0) {
        const char c = (char)Serial.read();
        if (c == '\n' || c == '\r') {
            if (_buffer.length() > 0) {
                handleLine(_buffer);
                _buffer = "";
            }
        } else if (_buffer.length() < 64) {
            _buffer += c;
        }
    }
}

void SerialConsole::handleLine(String line) {
    line.trim();

    if (line.startsWith("enroll ")) {
        String name = line.substring(7);
        name.trim();
        if (name.length() == 0) {
            Serial.println("[CON] usage: enroll <name>");
        } else {
            _fr.startEnrollment(name);
        }
    } else if (line == "cancel") {
        _fr.cancelEnrollment();
    } else if (line == "list") {
        _fr.listFaces();
    } else if (line.startsWith("delete ")) {
        String name = line.substring(7);
        name.trim();
        _fr.deleteFace(name);
    } else if (line == "wipe") {
        _fr.deleteAll();
    } else if (line == "status") {
        const char *state =
            _lock.state() == LockController::State::UNLOCKED ? "UNLOCKED" :
            _lock.state() == LockController::State::COOLDOWN ? "COOLDOWN" :
                                                               "LOCKED";
        Serial.printf("[CON] lock=%s, enrolled=%d, enrolling=%s\n",
                      state, _fr.enrolledCount(),
                      _fr.isEnrolling() ? "yes" : "no");
    } else if (line == "help") {
        printHelp();
    } else {
        Serial.printf("[CON] unknown command '%s' — try 'help'\n", line.c_str());
    }
}

void SerialConsole::printHelp() {
    Serial.println("SmartFaceLock commands:");
    Serial.println("  enroll <name>   start enrolling the next face seen");
    Serial.println("  cancel          abort enrollment");
    Serial.println("  list            print enrolled faces");
    Serial.println("  delete <name>   remove one enrolled face");
    Serial.println("  wipe            remove ALL enrolled faces");
    Serial.println("  status          print lock state and face count");
    Serial.println("  help            this list");
}
