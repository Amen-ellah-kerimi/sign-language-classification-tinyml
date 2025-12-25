/* Copyright 2025 Sign Language Recognition Project
 *
 * Detection responder - processes and displays results
 */

#ifndef SIGN_LANGUAGE_DETECTION_RESPONDER_H_
#define SIGN_LANGUAGE_DETECTION_RESPONDER_H_

#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"

// Called every time the results of a detection run are available.
// The `output` pointer is the output from the model and contains the
// scores for all 24 sign language classes.
// The `predicted_class` and `confidence` are outputs set by this function.
void RespondToDetection(tflite::ErrorReporter* error_reporter,
                        int8_t* output, int8_t* predicted_class,
                        int8_t* confidence, unsigned long inference_time);

#endif  // SIGN_LANGUAGE_DETECTION_RESPONDER_H_
