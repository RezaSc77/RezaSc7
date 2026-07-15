#include "CameraModule.h"
#include "config.h"

#include <Arduino.h>

bool CameraModule::begin() {
    camera_config_t cfg = {};

    cfg.ledc_channel = LEDC_CHANNEL_0;
    cfg.ledc_timer   = LEDC_TIMER_0;

    cfg.pin_pwdn  = CAM_PIN_PWDN;
    cfg.pin_reset = CAM_PIN_RESET;
    cfg.pin_xclk  = CAM_PIN_XCLK;
    cfg.pin_sscb_sda = CAM_PIN_SIOD;
    cfg.pin_sscb_scl = CAM_PIN_SIOC;
    cfg.pin_d7 = CAM_PIN_D7;
    cfg.pin_d6 = CAM_PIN_D6;
    cfg.pin_d5 = CAM_PIN_D5;
    cfg.pin_d4 = CAM_PIN_D4;
    cfg.pin_d3 = CAM_PIN_D3;
    cfg.pin_d2 = CAM_PIN_D2;
    cfg.pin_d1 = CAM_PIN_D1;
    cfg.pin_d0 = CAM_PIN_D0;
    cfg.pin_vsync = CAM_PIN_VSYNC;
    cfg.pin_href  = CAM_PIN_HREF;
    cfg.pin_pclk  = CAM_PIN_PCLK;

    cfg.xclk_freq_hz = 20000000;
    cfg.pixel_format = PIXFORMAT_JPEG;

    // QVGA keeps the RGB888 working buffer (320*240*3 ≈ 225 KB) well
    // inside PSRAM and is the resolution the MTMN detector expects.
    cfg.frame_size   = FRAMESIZE_QVGA;
    cfg.jpeg_quality = 12;
    cfg.fb_count     = psramFound() ? 2 : 1;

    esp_err_t err = esp_camera_init(&cfg);
    if (err != ESP_OK) {
        Serial.printf("[CAM] init failed: 0x%x\n", err);
        return false;
    }

    // Slightly boost saturation/brightness for indoor lighting.
    sensor_t *s = esp_camera_sensor_get();
    if (s != nullptr) {
        s->set_framesize(s, FRAMESIZE_QVGA);
        s->set_brightness(s, 1);
        s->set_saturation(s, 0);
    }
    return true;
}

camera_fb_t *CameraModule::capture() {
    return esp_camera_fb_get();
}

void CameraModule::release(camera_fb_t *fb) {
    if (fb != nullptr) {
        esp_camera_fb_return(fb);
    }
}
