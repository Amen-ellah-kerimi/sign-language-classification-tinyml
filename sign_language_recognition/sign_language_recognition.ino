/* Copyright 2025 Sign Language Recognition Project
 * Based on TensorFlow Lite Micro person detection example
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 */

#include <TensorFlowLite_ESP32.h>

#include "main_functions.h"
#include "detection_responder.h"
#include "image_provider.h"
#include "model_settings.h"
#include "sign_language_model_data.h"

#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_log.h>

#include "esp_main.h"

// Globals, used for compatibility with Arduino-style sketches.
namespace {
tflite::ErrorReporter* error_reporter = nullptr;
const tflite::Model* model = nullptr;
tflite::MicroInterpreter* interpreter = nullptr;
TfLiteTensor* input = nullptr;

// Memory allocation for model operations
#ifdef CONFIG_IDF_TARGET_ESP32S3
constexpr int kTensorArenaSize = 350 * 1024;  // 350KB for ESP32-S3
#else
constexpr int kTensorArenaSize = 350 * 1024;  // 350KB for ESP32
#endif

static uint8_t *tensor_arena;
} // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  Serial.begin(115200);
  
  // Wait for serial connection
  delay(2000);
  
  Serial.println("\n========================================");
  Serial.println("  Sign Language Recognition - ESP32-CAM");
  Serial.println("========================================\n");
  
  // Set up logging.
  static tflite::MicroErrorReporter micro_error_reporter;
  error_reporter = &micro_error_reporter;

  // Map the model into a usable data structure.
  model = tflite::GetModel(g_sign_language_model_data);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    TF_LITE_REPORT_ERROR(error_reporter,
                         "Model provided is schema version %d not equal "
                         "to supported version %d.",
                         model->version(), TFLITE_SCHEMA_VERSION);
    return;
  }

  // Allocate tensor arena from heap
  if (tensor_arena == NULL) {
    tensor_arena = (uint8_t *) heap_caps_malloc(kTensorArenaSize, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  }
  if (tensor_arena == NULL) {
    Serial.println("❌ Couldn't allocate memory of %d bytes");
    return;
  }

  // Pull in only the operation implementations we need.
  static tflite::MicroMutableOpResolver<5> micro_op_resolver;
  micro_op_resolver.AddConv2D();
  micro_op_resolver.AddMaxPool2D();
  micro_op_resolver.AddReshape();
  micro_op_resolver.AddFullyConnected();
  micro_op_resolver.AddSoftmax();

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      model, micro_op_resolver, tensor_arena, kTensorArenaSize, error_reporter);
  interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    TF_LITE_REPORT_ERROR(error_reporter, "AllocateTensors() failed");
    return;
  }

  // Get information about the memory area to use for the model's input.
  input = interpreter->input(0);

#ifndef CLI_ONLY_INFERENCE
  // Initialize the camera
  TfLiteStatus init_status = InitCamera(error_reporter);
  if (init_status != kTfLiteOk) {
    TF_LITE_REPORT_ERROR(error_reporter, "InitCamera failed");
    return;
  }
#endif

  // Print model information
  Serial.println("📊 Model Information:");
  Serial.printf("   Input: [%d, %d, %d, %d]\n", 
                input->dims->data[0], input->dims->data[1],
                input->dims->data[2], input->dims->data[3]);
  Serial.printf("   Arena: %d / %d bytes used\n", 
                interpreter->arena_used_bytes(), kTensorArenaSize);
  Serial.println("\n✅ Setup complete!\n");
}

void loop() {
  // Get image from provider.
  if (kTfLiteOk != GetImage(error_reporter, kNumCols, kNumRows, kNumChannels,
                            input->data.int8)) {
    TF_LITE_REPORT_ERROR(error_reporter, "Image capture failed.");
  }

  // Run the model on this input and make sure it succeeds.
  unsigned long start = millis();
  if (kTfLiteOk != interpreter->Invoke()) {
    TF_LITE_REPORT_ERROR(error_reporter, "Invoke failed.");
  }
  unsigned long inference_time = millis() - start;

  TfLiteTensor* output = interpreter->output(0);

  // Process the inference results.
  int8_t predicted_class;
  int8_t confidence;
  RespondToDetection(error_reporter, output->data.int8, 
                     &predicted_class, &confidence, inference_time);

  // Short delay between inferences
  delay(1000);
}
