/* Copyright 2025 Sign Language Recognition Project
 * Based on TensorFlow Lite person detection example
 *
 * Image provider implementation for ESP32-CAM
 */

#include <cstdlib>
#include <cstring>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"

#include "app_camera_esp.h"
#include "esp_camera.h"
#include "model_settings.h"
#include "image_provider.h"
#include "esp_main.h"

static const char* TAG = "image_provider";

static uint16_t *display_buf = nullptr;

// Initialize the camera module
TfLiteStatus InitCamera(tflite::ErrorReporter* error_reporter) {
#ifdef CLI_ONLY_INFERENCE
  ESP_LOGI(TAG, "CLI_ONLY_INFERENCE enabled, skipping camera init");
  return kTfLiteOk;
#endif

#ifdef DISPLAY_SUPPORT
  // Allocate display buffer if display is supported
  if (display_buf == nullptr) {
    // Buffer for 96x96 display (upscaled from 28x28)
    display_buf = (uint16_t *) heap_caps_malloc(96 * 96 * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  }
  if (display_buf == nullptr) {
    ESP_LOGE(TAG, "Couldn't allocate display buffer");
    return kTfLiteError;
  }
#endif

  int ret = app_camera_init();
  if (ret != 0) {
    TF_LITE_REPORT_ERROR(error_reporter, "Camera init failed");
    return kTfLiteError;
  }
  
  TF_LITE_REPORT_ERROR(error_reporter, "Camera initialized");
  return kTfLiteOk;
}

void *image_provider_get_display_buf() {
  return (void *) display_buf;
}

// Get an image from the camera and preprocess it
TfLiteStatus GetImage(tflite::ErrorReporter* error_reporter, int image_width,
                      int image_height, int channels, int8_t* image_data) {
  
  // Capture image from camera
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    ESP_LOGE(TAG, "Camera capture failed");
    return kTfLiteError;
  }

  // Image should already be grayscale from camera config
  // Resize from camera resolution to model input size (28x28)
  
  float x_ratio = (float)fb->width / image_width;
  float y_ratio = (float)fb->height / image_height;
  
  for (int y = 0; y < image_height; y++) {
    for (int x = 0; x < image_width; x++) {
      // Bilinear downsampling
      int src_x = (int)(x * x_ratio);
      int src_y = (int)(y * y_ratio);
      
      // Bounds check
      if (src_x >= fb->width) src_x = fb->width - 1;
      if (src_y >= fb->height) src_y = fb->height - 1;
      
      // Get pixel value (grayscale)
      uint8_t pixel = fb->buf[src_y * fb->width + src_x];
      
      // Normalize and quantize to INT8 [-128, 127]
      // Subtract 128 to convert from [0, 255] to [-128, 127]
      image_data[y * image_width + x] = (int8_t)(pixel - 128);

#ifdef DISPLAY_SUPPORT
      // Upscale for display (28x28 -> 96x96)
      int display_scale = 96 / image_height;  // Should be ~3.4
      for (int dy = 0; dy < display_scale; dy++) {
        for (int dx = 0; dx < display_scale; dx++) {
          int display_x = x * display_scale + dx;
          int display_y = y * display_scale + dy;
          if (display_x < 96 && display_y < 96) {
            // Convert grayscale to RGB565 for display
            uint8_t gray = pixel;
            uint16_t rgb565 = ((gray & 0xF8) << 8) | ((gray & 0xFC) << 3) | (gray >> 3);
            display_buf[display_y * 96 + display_x] = rgb565;
          }
        }
      }
#endif
    }
  }

  // Return the frame buffer
  esp_camera_fb_return(fb);
  
  return kTfLiteOk;
}
