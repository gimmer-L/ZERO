#include "pid.h"
#include "config.h"

float Kp = DEFAULT_KP;
float Ki = DEFAULT_KI;
float Kd = DEFAULT_KD;
float lastError = 0;
float integral = 0;
float error = 0;
float PIDoutput = 0;

float computePID(float currentError) {
    float P = Kp * currentError;
    integral += currentError;
    if (integral > 100) integral = 100;
    if (integral < -100) integral = -100;
    float I = Ki * integral;
    float D = Kd * (currentError - lastError);
    float output = P + I + D;
    lastError = currentError;
    return output;
}

void resetPID() {
    integral = 0;
    lastError = 0;
}