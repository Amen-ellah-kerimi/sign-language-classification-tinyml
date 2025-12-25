/* Copyright 2025 Sign Language Recognition Project
 *
 * Image provider abstraction for camera input
 */

#ifndef SIGN_LANGUAGE_IMAGE_PROVIDER_H_
#define SIGN_LANGUAGE_IMAGE_PROVIDER_H_

#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"

// Returns buffer to be displayed
void *image_provider_get_display_buf();

// Gets image from camera and preprocesses it
TfLiteStatus GetImage(tflite::ErrorReporter* error_reporter, int image_width,
                      int image_height, int channels, int8_t* image_data);

// Initializes the camera
TfLiteStatus InitCamera(tflite::ErrorReporter* error_reporter);

#endif  // SIGN_LANGUAGE_IMAGE_PROVIDER_H_
