/*
 * Timers.cpp
 *
 *  Originally used for stepper STEP pulse generation (A4988).
 *  For XY-160D + DC motor + encoder, timers/ISRs are not needed.
 *  Keep initTimers() as a stub to preserve project structure.
 */

#include <Arduino.h>

// Keep the symbol so existing code that calls initTimers() still links.
// (You may also remove the call from .ino if you want.)
void initTimers() {
  // No-op
}
