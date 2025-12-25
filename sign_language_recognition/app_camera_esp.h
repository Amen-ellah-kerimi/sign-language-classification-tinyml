/* Copyright 2019 The TensorFlow Authors. All Rights Reserved.
 * Modified for Sign Language Recognition ESP32-CAM Project

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

#ifndef APP_CAMERA_ESP_H_
#define APP_CAMERA_ESP_H_

#include "esp_camera.h"
#include "esp_log.h"
#include "esp_system.h"
#include "sensor.h"

#include "esp_main.h"

// Camera pixel format
// For sign language recognition, we need grayscale images
// unless display support is enabled (which requires RGB565)
#if defined DISPLAY_SUPPORT
#define CAMERA_PIXEL_FORMAT PIXFORMAT_RGB565
#else
#define CAMERA_PIXEL_FORMAT PIXFORMAT_GRAYSCALE
#endif

// Camera frame size
// QVGA (320x240) provides good quality for downsampling to 28x28
// while keeping memory usage reasonable
#define CAMERA_FRAME_SIZE FRAMESIZE_QVGA

// AI-Thinker ESP32-CAM Pin Definitions
// This is the most common ESP32-CAM module
#define CAMERA_MODULE_NAME "AI-THINKER"
#define CAMERA_PIN_PWDN 32
#define CAMERA_PIN_RESET -1
#define CAMERA_PIN_XCLK 0
#define CAMERA_PIN_SIOD 26
#define CAMERA_PIN_SIOC 27

#define CAMERA_PIN_D7 35
#define CAMERA_PIN_D6 34
#define CAMERA_PIN_D5 39
#define CAMERA_PIN_D4 36
#define CAMERA_PIN_D3 21
#define CAMERA_PIN_D2 19
#define CAMERA_PIN_D1 18
#define CAMERA_PIN_D0 5
#define CAMERA_PIN_VSYNC 25
#define CAMERA_PIN_HREF 23
#define CAMERA_PIN_PCLK 22

// Camera clock frequency (15MHz is standard)
#define XCLK_FREQ_HZ 15000000

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the ESP32 camera
 * @return 0 on success, -1 on failure
 */
int app_camera_init();

#ifdef __cplusplus
}
#endif

#endif  // APP_CAMERA_ESP_H_
