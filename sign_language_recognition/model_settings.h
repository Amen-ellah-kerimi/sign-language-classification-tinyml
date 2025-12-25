/* Copyright 2025 Sign Language Recognition Project
 *
 * Model settings for sign language detection
 * All values derived from the trained model
 */

#ifndef SIGN_LANGUAGE_MODEL_SETTINGS_H_
#define SIGN_LANGUAGE_MODEL_SETTINGS_H_

#include <cstdint>

// Model input dimensions
constexpr int kNumCols = 28;
constexpr int kNumRows = 28;
constexpr int kNumChannels = 1;

constexpr int kMaxImageSize = kNumCols * kNumRows * kNumChannels;

// Number of sign language classes (A-Y, excluding J and Z)
constexpr int kCategoryCount = 24;

// Quantization parameters (from training)
constexpr float kInputScale = 0.003921568859368563f;  // 1/255
constexpr int8_t kInputZeroPoint = -128;

constexpr float kOutputScale = 0.00390625f;  // Update from notebook
constexpr int8_t kOutputZeroPoint = -128;

// Class labels
extern const char* kCategoryLabels[kCategoryCount];

#endif  // SIGN_LANGUAGE_MODEL_SETTINGS_H_
