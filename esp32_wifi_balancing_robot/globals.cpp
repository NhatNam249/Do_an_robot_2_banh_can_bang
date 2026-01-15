/*
 * globals.cpp
 *
 *  Created on: 25.09.2017
 *      Author: anonymous
 */

#include <Arduino.h>
#include "defines.h"

String MAC;  // MAC address of Wifi module

uint8_t cascade_control_loop_counter = 0;
uint8_t loop_counter = 0;        // To generate a medium loop 40Hz
uint8_t slow_loop_counter = 0;   // slow loop 2Hz
uint8_t sendBattery_counter = 0; // To send battery status
int16_t BatteryValue = 0;

long timer_old = 0;
long timer_value = 0;
float debugVariable = 0.0f;
float dt = 0.0f;

// Angle of the robot (used for stability control)
float angle_adjusted = 0.0f;
float angle_adjusted_Old = 0.0f;
float angle_adjusted_filtered = 0.0f;

// Default control values from constant definitions
float Kp = KP;
float Kd = KD;
float Kp_thr = KP_THROTTLE;
float Ki_thr = KI_THROTTLE;

float Kp_user = KP;
float Kd_user = KD;
float Kp_thr_user = KP_THROTTLE;
float Ki_thr_user = KI_THROTTLE;

float Kp_position = KP_POSITION;
float Kd_position = KD_POSITION;

bool newControlParameters = false;
bool modifing_control_parameters = false;

int16_t position_error_sum_M1 = 0;
int16_t position_error_sum_M2 = 0;

float PID_errorSum = 0.0f;
float PID_errorOld = 0.0f;
float PID_errorOld2 = 0.0f;
float setPointOld = 0.0f;

float target_angle = 0.0f;

int16_t throttle = 0;
float steering = 0.0f;

float max_throttle = MAX_THROTTLE;
float max_steering = MAX_STEERING;
float max_target_angle = MAX_TARGET_ANGLE;

float control_output = 0.0f;
float angle_offset = ANGLE_OFFSET;

boolean positionControlMode = false;
uint8_t mode = 0;  // default Normal

int16_t motor1 = 0;
int16_t motor2 = 0;

// position control
volatile int32_t steps1 = 0;
volatile int32_t steps2 = 0;
int32_t target_steps1 = 0;
int32_t target_steps2 = 0;
int16_t motor1_control = 0;
int16_t motor2_control = 0;

int16_t speed_M1 = 0, speed_M2 = 0;     // from encoder module
int16_t actual_robot_speed = 0;
int16_t actual_robot_speed_Old = 0;
float estimated_speed_filtered = 0.0f;  // Estimated robot speed

// OSC output variables
uint8_t OSCpage = 1;
uint8_t OSCnewMessage = 0;

float OSCfader[4] = {0.5f, 0.5f, 0.5f, 0.5f};
float OSCxy1_x = 0.0f;
float OSCxy1_y = 0.0f;
float OSCxy2_x = 0.0f;
float OSCxy2_y = 0.0f;

uint8_t OSCpush[4] = {0, 0, 0, 0};
uint8_t OSCtoggle[4] = {0, 0, 0, 0};
uint8_t OSCmove_mode = 0;
int16_t OSCmove_speed = 0;
int16_t OSCmove_steps1 = 0;
int16_t OSCmove_steps2 = 0;
