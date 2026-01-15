#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

void Motors_init();
void setMotorSpeedM1(int m1);
void setMotorSpeedM2(int m2);
// Thêm tham số linh hoạt để khớp với mọi cách gọi từ file chính
void updateEncoders(int dummy1 = 0, int dummy2 = 0); 

#endif