/* Copyright 2025 Sign Language Recognition Project
 *
 * Detection responder implementation
 */

#include "detection_responder.h"
#include "model_settings.h"
#include <cmath>

#ifdef DISPLAY_SUPPORT
#include "esp_main.h"
#include "esp_lcd.h"
#include "image_provider.h"
#endif

static int detection_count = 0;
static const int kDetectionThreshold = 60;  // 60% confidence threshold

void RespondToDetection(tflite::ErrorReporter* error_reporter,
                        int8_t* output, int8_t* predicted_class,
                        int8_t* confidence, unsigned long inference_time) {
  
  detection_count++;
  
  // Dequantize output and find maximum probability
  float max_prob = -1000.0f;
  int max_idx = -1;
  
  float probs[kCategoryCount];
  
  for (int i = 0; i < kCategoryCount; i++) {
    // Dequantize: value = (quantized - zero_point) * scale
    float prob = (output[i] - kOutputZeroPoint) * kOutputScale;
    probs[i] = prob;
    
    if (prob > max_prob) {
      max_prob = prob;
      max_idx = i;
    }
  }
  
  // Calculate softmax for confidence
  float exp_sum = 0.0f;
  for (int i = 0; i < kCategoryCount; i++) {
    exp_sum += exp(probs[i]);
  }
  
  float confidence_value = (exp(max_prob) / exp_sum) * 100.0f;
  
  *predicted_class = max_idx;
  *confidence = (int8_t)confidence_value;
  
  // Print results
  TF_LITE_REPORT_ERROR(error_reporter, 
                       "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  TF_LITE_REPORT_ERROR(error_reporter,
                       "Detection #%d", detection_count);
  TF_LITE_REPORT_ERROR(error_reporter,
                       "🔤 Predicted: %s", kCategoryLabels[max_idx]);
  TF_LITE_REPORT_ERROR(error_reporter,
                       "📊 Confidence: %d%%", (int)confidence_value);
  TF_LITE_REPORT_ERROR(error_reporter,
                       "⏱️  Inference: %lu ms", inference_time);
  
  // Confidence indicator
  if (confidence_value > 80.0f) {
    TF_LITE_REPORT_ERROR(error_reporter, "✅ High confidence");
  } else if (confidence_value > 60.0f) {
    TF_LITE_REPORT_ERROR(error_reporter, "⚠️  Medium confidence");
  } else {
    TF_LITE_REPORT_ERROR(error_reporter, "❌ Low confidence");
  }
  
  // Display top 3 predictions
  TF_LITE_REPORT_ERROR(error_reporter, "\n🔝 Top 3 predictions:");
  
  for (int rank = 0; rank < 3 && rank < kCategoryCount; rank++) {
    int top_idx = 0;
    float top_val = probs[0];
    
    // Find highest remaining probability
    for (int i = 1; i < kCategoryCount; i++) {
      if (probs[i] > top_val) {
        top_val = probs[i];
        top_idx = i;
      }
    }
    
    float prob_percent = (exp(top_val) / exp_sum) * 100.0f;
    
    TF_LITE_REPORT_ERROR(error_reporter,
                         "   %d. %s: %d%%", 
                         rank + 1, kCategoryLabels[top_idx], (int)prob_percent);
    
    // Mark as used
    probs[top_idx] = -1000.0f;
  }
  
  TF_LITE_REPORT_ERROR(error_reporter,
                       "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");

#ifdef DISPLAY_SUPPORT
  // Update display with results
  void *display_buf = image_provider_get_display_buf();
  if (display_buf != nullptr) {
    // Show green bar for high confidence, red for low
    uint16_t bar_color = (confidence_value > kDetectionThreshold) ? 0x07E0 : 0xF800;
    esp_lcd_draw_bar((uint16_t*)display_buf, bar_color);
    esp_lcd_write((uint16_t*)display_buf);
  }
#endif
}
