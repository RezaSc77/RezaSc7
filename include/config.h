/**
 * @file config.h
 * @brief Central configuration for SmartFaceLock.
 *
 * All user-tunable pins and timings live here so no other module
 * needs to be touched for a wiring or behaviour change.
 */
#ifndef SMARTFACELOCK_CONFIG_H
#define SMARTFACELOCK_CONFIG_H

/* ---------------------------------------------------------------------------
 * GPIO assignment (free pins on the AI Thinker ESP32-CAM when the
 * SD card slot is unused — see docs/WIRING.md)
 * ------------------------------------------------------------------------ */
#define PIN_RELAY        13   ///< Relay module IN pin (door strike / lock)
#define PIN_EXIT_BUTTON  14   ///< Momentary push button to GND (request-to-exit)
#define PIN_STATUS_LED   15   ///< External status LED (through 220 Ω to GND)

/** Set to 1 if your relay board is active-LOW (most opto-isolated boards). */
#define RELAY_ACTIVE_LOW  0

/* ---------------------------------------------------------------------------
 * Lock behaviour
 * ------------------------------------------------------------------------ */
#define UNLOCK_DURATION_MS   3000UL  ///< Door stays unlocked for 3 s
#define COOLDOWN_DURATION_MS 5000UL  ///< Recognition ignored for 5 s after relock

/**
 * Anti-repeat: after an unlock, the same face must leave the frame for
 * this many consecutive detection-free frames before it can trigger
 * another unlock. Prevents one person standing in front of the camera
 * from re-firing the relay forever.
 */
#define ANTI_REPEAT_CLEAR_FRAMES  5

/* ---------------------------------------------------------------------------
 * Face recognition
 * ------------------------------------------------------------------------ */
#define FACE_ID_SLOTS        7   ///< Max enrolled faces kept in flash
#define ENROLL_CONFIRM_TIMES 5   ///< Samples averaged per enrollment

/* ---------------------------------------------------------------------------
 * Serial console
 * ------------------------------------------------------------------------ */
#define SERIAL_BAUD 115200

/* ---------------------------------------------------------------------------
 * AI Thinker ESP32-CAM camera pin map (fixed by the board layout)
 * ------------------------------------------------------------------------ */
#define CAM_PIN_PWDN    32
#define CAM_PIN_RESET   -1
#define CAM_PIN_XCLK     0
#define CAM_PIN_SIOD    26
#define CAM_PIN_SIOC    27
#define CAM_PIN_D7      35
#define CAM_PIN_D6      34
#define CAM_PIN_D5      39
#define CAM_PIN_D4      36
#define CAM_PIN_D3      21
#define CAM_PIN_D2      19
#define CAM_PIN_D1      18
#define CAM_PIN_D0       5
#define CAM_PIN_VSYNC   25
#define CAM_PIN_HREF    23
#define CAM_PIN_PCLK    22

#endif // SMARTFACELOCK_CONFIG_H
