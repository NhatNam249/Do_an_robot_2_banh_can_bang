/*
 * Control.cpp
 *
 *  Created on: 25.09.2017
 *      Author: anonymous
 */

#include <Arduino.h>
#include "defines.h"
#include "globals.h"

// PD controller implementation (Proportional, derivative). DT in seconds
float stabilityPDControl(float DT, float input, float setPoint, float Kp, float Kd)
{
  if (DT <= 0.0f) return 0.0f;

  float error = setPoint - input;

  // Kd is implemented in two parts:
  //  1) Setpoint change (limited)
  //  2) Input change
  float Kd_setPoint = constrain((setPoint - setPointOld), -8.0f, 8.0f);
  float output = Kp * error + (Kd * Kd_setPoint - Kd * (input - PID_errorOld)) / DT;

  // For derivative, store only input component
  PID_errorOld = input;
  setPointOld = setPoint;
  return output;
}

// PI controller implementation (Proportional, integral). DT in seconds
float speedPIControl(float DT, float input, float setPoint, float Kp, float Ki)
{
  if (DT <= 0.0f) return 0.0f;

  float error = setPoint - input;

  // Anti-windup (keep same constants)
  PID_errorSum += constrain(error, (float)-ITERM_MAX_ERROR, (float)ITERM_MAX_ERROR);
  PID_errorSum  = constrain(PID_errorSum, (float)-ITERM_MAX, (float)ITERM_MAX);

  // Integral term uses DT (seconds)
  float output = Kp * error + Ki * PID_errorSum * DT;
  return output;
}

float positionPDControl(long actualPos, long setPointPos, float Kpp, float Kdp, float speedM)
{
  float P = constrain(Kpp * (float)(setPointPos - actualPos), -115.0f, 115.0f); // Limit command
  float output = P + Kdp * speedM;
  return output;
}
