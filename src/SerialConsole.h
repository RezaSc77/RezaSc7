/**
 * @file SerialConsole.h
 * @brief Line-based serial command console for enrollment management.
 *
 * Commands (115200 baud, newline-terminated):
 *   enroll <name>   start enrolling the next face seen
 *   cancel          abort an in-progress enrollment
 *   list            print enrolled faces
 *   delete <name>   remove one enrolled face
 *   wipe            remove ALL enrolled faces
 *   status          print lock state and face count
 *   help            print this list
 */
#ifndef SMARTFACELOCK_SERIAL_CONSOLE_H
#define SMARTFACELOCK_SERIAL_CONSOLE_H

#include <Arduino.h>

class FaceRecognizer;
class LockController;

class SerialConsole {
public:
    SerialConsole(FaceRecognizer &fr, LockController &lock)
        : _fr(fr), _lock(lock) {}

    /** Poll Serial and execute any complete command line. */
    void update();

private:
    void handleLine(String line);
    static void printHelp();

    FaceRecognizer &_fr;
    LockController &_lock;
    String          _buffer;
};

#endif // SMARTFACELOCK_SERIAL_CONSOLE_H
