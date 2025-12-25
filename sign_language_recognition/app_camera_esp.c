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

#include "app_camera_esp.h"
#include "driver/gpio.h"

static const char *TAG = "app_camera";

int app_camera_init() {
  // Configure camera
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = CAMERA_PIN_D0;
  config.pin_d1 = CAMERA_PIN_D1;
  config.pin_d2 = CAMERA_PIN_D2;
  config.pin_d3 = CAMERA_PIN_D3;
  config.pin_d4 = CAMERA_PIN_D4;
  config.pin_d5 = CAMERA_PIN_D5;
  config.pin_d6 = CAMERA_PIN_D6;
  config.pin_d7 = CAMERA_PIN_D7;
  config.pin_xclk = CAMERA_PIN_XCLK;
  config.pin_pclk = CAMERA_PIN_PCLK;
  config.pin_vsync = CAMERA_PIN_VSYNC;
  config.pin_href = CAMERA_PIN_HREF;
  config.pin_sscb_sda = CAMERA_PIN_SIOD;
  config.pin_sscb_scl = CAMERA_PIN_SIOC;
  config.pin_pwdn = CAMERA_PIN_PWDN;
  config.pin_reset = CAMERA_PIN_RESET;
  config.xclk_freq_hz = XCLK_FREQ_HZ;
  config.pixel_format = CAMERA_PIXEL_FORMAT;
  config.frame_size = CAMERA_FRAME_SIZE;
  config.jpeg_quality = 10;
  config.fb_count = 2;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Camera init failed with error 0x%x", err);
    return -1;
  }

  // Get camera sensor and adjust settings for better hand sign recognition
  sensor_t *s = esp_camera_sensor_get();
  
  // Flip vertically if needed (AI-Thinker modules are typically mounted upside down)
  s->set_vflip(s, 1);
  
  // Adjust sensor settings for better contrast and clarity
  // Important for distinguishing finger positions in sign language
  s->set_brightness(s, 0);     // Default brightness
  s->set_contrast(s, 1);       // Slightly increase contrast
  s->set_saturation(s, 0);     // Default saturation (grayscale anyway)
  s->set_whitebal(s, 1);       // Enable white balance
  s->set_awb_gain(s, 1);       // Enable auto white balance gain
  s->set_exposure_ctrl(s, 1);  // Enable auto exposure
  s->set_aec2(s, 1);           // Enable AEC DSP
  s->set_gain_ctrl(s, 1);      // Enable AGC
  s->set_agc_gain(s, 0);       // Default AGC gain
  s->set_gainceiling(s, (gainceiling_t)6); // Maximum gain ceiling
  
  ESP_LOGI(TAG, "Camera initialized successfully: %s", CAMERA_MODULE_NAME);
  ESP_LOGI(TAG, "Frame size: QVGA (320x240)");
  ESP_LOGI(TAG, "Pixel format: %s", CAMERA_PIXEL_FORMAT == PIXFORMAT_GRAYSCALE ? "GRAYSCALE" : "RGB565");
  
  return 0;
}
