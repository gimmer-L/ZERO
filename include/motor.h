#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

// 速度变量（可在外部修改）
extern int baseSpeed;
extern int minSpeed;
extern int maxSpeed;
extern int leftPWM;
extern int rightPWM;

// 电机初始化、停止、调速
void initMotors();
void stopMotors();
void setMotorSpeed(int left, int right);

#endif