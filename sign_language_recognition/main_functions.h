/* Copyright 2025 Sign Language Recognition Project
 *
 * Main function declarations
 */

#ifndef SIGN_LANGUAGE_MAIN_FUNCTIONS_H_
#define SIGN_LANGUAGE_MAIN_FUNCTIONS_H_

// Initializes all data needed for the example. The name is important, and needs
// to be setup() for Arduino compatibility.
void setup();

// Runs one iteration of data gathering and inference. This should be called
// repeatedly from the application code. The name needs to be loop() for Arduino
// compatibility.
void loop();

#endif  // SIGN_LANGUAGE_MAIN_FUNCTIONS_H_
