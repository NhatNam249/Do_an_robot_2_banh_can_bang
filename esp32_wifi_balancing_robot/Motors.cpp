#include "Motors.h"
#include "defines.h"

void Motors_init() {
    pinMode(PIN_M1_IN1, OUTPUT);
    pinMode(PIN_M1_IN2, OUTPUT);
    pinMode(PIN_M1_PWM, OUTPUT);
    pinMode(PIN_M2_IN1, OUTPUT);
    pinMode(PIN_M2_IN2, OUTPUT);
    pinMode(PIN_M2_PWM, OUTPUT);
    
    // Cấu hình PWM cho ESP32
    ledcSetup(0, 5000, 8); 
    ledcSetup(1, 5000, 8); 
    ledcAttachPin(PIN_M1_PWM, 0);
    ledcAttachPin(PIN_M2_PWM, 1);
}

// Hàm điều khiển Motor 1 (Phải)
void setMotorSpeedM1(int m1) {
    m1 = constrain(m1, -255, 255);
    if (m1 >= 0) {
        digitalWrite(PIN_M1_IN1, HIGH);
        digitalWrite(PIN_M1_IN2, LOW);
        ledcWrite(0, m1);
    } else {
        digitalWrite(PIN_M1_IN1, LOW);
        digitalWrite(PIN_M1_IN2, HIGH);
        ledcWrite(0, -m1);
    }
}

// Hàm điều khiển Motor 2 (Trái)
void setMotorSpeedM2(int m2) {
    m2 = constrain(m2, -255, 255);
    if (m2 >= 0) {
        digitalWrite(PIN_M2_IN1, HIGH);
        digitalWrite(PIN_M2_IN2, LOW);
        ledcWrite(1, m2);
    } else {
        digitalWrite(PIN_M2_IN1, LOW);
        digitalWrite(PIN_M2_IN2, HIGH);
        ledcWrite(1, -m2);
    }
}
// Hàm giả lập để khớp với file chính, không thực hiện tính toán
void updateEncoders(int dummy1, int dummy2) {
    // Chừa trống vì bạn dùng motor DC không có encoder trong bộ code này
}