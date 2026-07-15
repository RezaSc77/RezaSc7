#include "FaceRecognizer.h"
#include "config.h"

#include <Arduino.h>
#include "img_converters.h"

bool FaceRecognizer::begin() {
    // MTMN detector tuning — FAST profile is plenty for a door camera
    // at < 1.5 m and roughly halves the per-frame latency vs NORMAL.
    _mtmn = mtmn_init_config();

    face_id_name_init(&_idList, FACE_ID_SLOTS, ENROLL_CONFIRM_TIMES);

    // Restore any faces enrolled during previous power cycles.
    read_face_id_from_flash_with_name(&_idList);
    Serial.printf("[FR] %d face(s) loaded from flash\n", _idList.count);
    return true;
}

FaceResult FaceRecognizer::processFrame(camera_fb_t *fb, String &matchedName) {
    if (fb == nullptr) {
        return FaceResult::ERROR;
    }

    dl_matrix3du_t *image = dl_matrix3du_alloc(1, fb->width, fb->height, 3);
    if (image == nullptr) {
        Serial.println("[FR] dl_matrix3du_alloc failed (image)");
        return FaceResult::ERROR;
    }

    FaceResult result = FaceResult::NO_FACE;

    if (!fmt2rgb888(fb->buf, fb->len, fb->format, image->item)) {
        Serial.println("[FR] fmt2rgb888 failed");
        dl_matrix3du_free(image);
        return FaceResult::ERROR;
    }

    box_array_t *boxes = face_detect(image, &_mtmn);
    if (boxes != nullptr) {
        dl_matrix3du_t *aligned = dl_matrix3du_alloc(1, FACE_WIDTH, FACE_HEIGHT, 3);
        if (aligned != nullptr) {
            if (align_face(boxes, image, aligned) == ESP_OK) {
                // Extract the face ID vector used by both enrollment
                // and recognition.
                dl_matrix3d_t *faceId = get_face_id(aligned);
                if (faceId != nullptr) {
                    if (_enrolling) {
                        int8_t left = enroll_face_id_to_flash_with_name(
                            &_idList, faceId, _enrollName);
                        if (left > 0) {
                            _samplesLeft = left;
                            Serial.printf("[FR] enrolling '%s': %d sample(s) to go\n",
                                          _enrollName, left);
                            result = FaceResult::ENROLL_SAMPLE;
                        } else {
                            Serial.printf("[FR] enrolled '%s' (stored to flash)\n",
                                          _enrollName);
                            _enrolling = false;
                            result = FaceResult::ENROLL_DONE;
                        }
                    } else if (_idList.count > 0) {
                        face_id_node *match =
                            recognize_face_with_name(&_idList, faceId);
                        if (match != nullptr) {
                            matchedName = match->id_name;
                            result = FaceResult::MATCH;
                        } else {
                            result = FaceResult::UNKNOWN_FACE;
                        }
                    } else {
                        result = FaceResult::UNKNOWN_FACE;
                    }
                    dl_matrix3d_free(faceId);
                } else {
                    Serial.println("[FR] get_face_id failed");
                    result = FaceResult::ERROR;
                }
            } else {
                // A box without usable landmarks — treat as no face.
                result = FaceResult::NO_FACE;
            }
            dl_matrix3du_free(aligned);
        } else {
            Serial.println("[FR] dl_matrix3du_alloc failed (aligned)");
            result = FaceResult::ERROR;
        }

        dl_lib_free(boxes->score);
        dl_lib_free(boxes->box);
        dl_lib_free(boxes->landmark);
        dl_lib_free(boxes);
    }

    dl_matrix3du_free(image);
    return result;
}

void FaceRecognizer::startEnrollment(const String &name) {
    strncpy(_enrollName, name.c_str(), sizeof(_enrollName) - 1);
    _enrollName[sizeof(_enrollName) - 1] = '\0';
    _enrolling = true;
    _samplesLeft = ENROLL_CONFIRM_TIMES;
    Serial.printf("[FR] enrollment started for '%s' — look at the camera\n",
                  _enrollName);
}

void FaceRecognizer::cancelEnrollment() {
    if (_enrolling) {
        _enrolling = false;
        Serial.println("[FR] enrollment cancelled");
    }
}

int FaceRecognizer::enrolledCount() {
    return _idList.count;
}

void FaceRecognizer::listFaces() {
    Serial.printf("[FR] %d/%d ID slots used\n", _idList.count, FACE_ID_SLOTS);
    face_id_node *node = _idList.head;
    for (int i = 0; i < _idList.count && node != nullptr; i++) {
        Serial.printf("  %d: %s\n", i, node->id_name);
        node = node->next;
    }
}

bool FaceRecognizer::deleteFace(const String &name) {
    char buf[ENROLL_NAME_LEN] = {0};
    strncpy(buf, name.c_str(), sizeof(buf) - 1);
    int8_t left = delete_face_id_in_flash_with_name(&_idList, buf);
    if (left < 0) {
        Serial.printf("[FR] no enrolled face named '%s'\n", name.c_str());
        return false;
    }
    Serial.printf("[FR] deleted '%s' (%d remaining)\n", name.c_str(), left);
    return true;
}

void FaceRecognizer::deleteAll() {
    delete_face_all_in_flash_with_name(&_idList);
    Serial.println("[FR] all enrolled faces deleted");
}
