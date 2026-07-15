/**
 * @file FaceRecognizer.h
 * @brief On-device face detection + recognition built on the ESP-Face
 *        libraries bundled with Arduino-ESP32 core 1.0.6
 *        (fd_forward / fr_forward / fr_flash).
 *
 * Enrolled face IDs are persisted to flash so they survive reboots.
 */
#ifndef SMARTFACELOCK_FACE_RECOGNIZER_H
#define SMARTFACELOCK_FACE_RECOGNIZER_H

#include <Arduino.h>

#include "esp_camera.h"
#include "fd_forward.h"
#include "fr_forward.h"
#include "fr_flash.h"

/** Result of processing one camera frame. */
enum class FaceResult {
    NO_FACE,        ///< No face in the frame
    UNKNOWN_FACE,   ///< A face was seen but it is not enrolled
    MATCH,          ///< An enrolled face was recognised
    ENROLL_SAMPLE,  ///< Enrolling: one more sample captured
    ENROLL_DONE,    ///< Enrolling: finished, ID stored to flash
    ERROR           ///< Out of memory / conversion failure
};

class FaceRecognizer {
public:
    bool begin();

    /**
     * Run detection (and recognition or enrollment) on one JPEG frame.
     * @param fb           frame from CameraModule::capture()
     * @param matchedName  on MATCH, receives the enrolled name
     * @return outcome for this frame
     */
    FaceResult processFrame(camera_fb_t *fb, String &matchedName);

    /** Start enrolling the next detected face under @p name. */
    void startEnrollment(const String &name);

    /** Abort an in-progress enrollment. */
    void cancelEnrollment();

    bool isEnrolling() const { return _enrolling; }

    /** Number of IDs currently stored. */
    int enrolledCount();

    /** Print the enrolled ID list to Serial. */
    void listFaces();

    /** Delete one enrolled face by name. @return true if found. */
    bool deleteFace(const String &name);

    /** Wipe every enrolled face from flash. */
    void deleteAll();

private:
    mtmn_config_t     _mtmn = {};
    face_id_name_list _idList = {};
    bool              _enrolling = false;
    int8_t            _samplesLeft = 0;
    char              _enrollName[ENROLL_NAME_LEN] = {0};
};

#endif // SMARTFACELOCK_FACE_RECOGNIZER_H
