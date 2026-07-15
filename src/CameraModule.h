/**
 * @file CameraModule.h
 * @brief Thin wrapper around the esp32-camera driver for the
 *        AI Thinker ESP32-CAM board.
 */
#ifndef SMARTFACELOCK_CAMERA_MODULE_H
#define SMARTFACELOCK_CAMERA_MODULE_H

#include "esp_camera.h"

class CameraModule {
public:
    /**
     * Initialise the OV2640 sensor with settings suitable for face
     * recognition (QVGA JPEG, PSRAM frame buffers).
     * @return true on success.
     */
    bool begin();

    /** Grab a frame. Caller must release it with release(). */
    camera_fb_t *capture();

    /** Return a frame buffer to the driver. */
    void release(camera_fb_t *fb);
};

#endif // SMARTFACELOCK_CAMERA_MODULE_H
