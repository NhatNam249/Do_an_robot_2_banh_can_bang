/*
 * Control.h
 *
 *  Created on: 25.09.2017
 *      Author: anonymous
 */

#ifndef CONTROL_H_
#define CONTROL_H_

// DT in seconds
float stabilityPDControl(float DT, float input, float setPoint, float Kp, float Kd);

// Use float to match encoder-based speed estimation (estimated_speed_filtered is float)
float speedPIControl(float DT, float input, float setPoint, float Kp, float Ki);

// speedM should be float (encoder speed can be fractional)
float positionPDControl(long actualPos, long setPointPos, float Kpp, float Kdp, float speedM);

#endif /* CONTROL_H_ */
