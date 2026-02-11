#ifndef PID_H
#define PID_H

#include <Arduino.h>

// PID 参数（可在线修改）
extern float Kp;
extern float Ki;
extern float Kd;
extern float lastError;
extern float integral;
extern float error;
extern float PIDoutput;

// PID 计算和重置
float computePID(float currentError);
void resetPID();

#endif