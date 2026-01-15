#ifndef DEFINES_H_
#define DEFINES_H_
/////////////DEBUGGGGGGGGGGGGGGGGGGGGGG///////////////////
// ===== XY-160D MOTOR DRIVER PINS =====
#define PIN_M1_IN1 27
#define PIN_M1_IN2 14
#define PIN_M1_PWM 25

#define PIN_M2_IN1 26
#define PIN_M2_IN2 4
#define PIN_M2_PWM 13

// ===== ENCODER PINS (quadrature A/B) =====
#define PIN_ENC1_A 34
#define PIN_ENC1_B 35
#define PIN_ENC2_A 32
#define PIN_ENC2_B 33

// ===== OTHER IO =====
//#define PIN_SERVO 13
#define PIN_LED 18
#define PIN_WIFI_LED 2
#define PIN_BUZZER 19

// NORMAL MODE PARAMETERS
#define MAX_THROTTLE 550
#define MAX_STEERING 140
#define MAX_TARGET_ANGLE 14

// PRO MODE
#define MAX_THROTTLE_PRO 780
#define MAX_STEERING_PRO 260
#define MAX_TARGET_ANGLE_PRO 26

// Default control terms
#define KP 0.32
#define KD 0.050
#define KP_THROTTLE 0.080
#define KI_THROTTLE 0.1
#define KP_POSITION 0.06
#define KD_POSITION 0.45

// Raiseup gains
#define KP_RAISEUP 0.1
#define KD_RAISEUP 0.16
#define KP_THROTTLE_RAISEUP 0
#define KI_THROTTLE_RAISEUP 0.0

#define MAX_CONTROL_OUTPUT 500
#define ITERM_MAX_ERROR 30
#define ITERM_MAX 10000
#define ANGLE_OFFSET 0.0

// Servo definitions
//#define SERVO_AUX_NEUTRO 4444
//#define SERVO_MIN_PULSEWIDTH (SERVO_AUX_NEUTRO - 2700)
//#define SERVO_MAX_PULSEWIDTH (SERVO_AUX_NEUTRO + 2700)

#define ZERO_SPEED 0xffffff
#define RAD2GRAD 57.2957795
#define GRAD2RAD 0.0174532925199432957

#endif
