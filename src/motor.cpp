#include "motor.h"
#include "config.h"

// 引脚定义
const uint8_t IN[4] = {PIN_IN1, PIN_IN2, PIN_IN3, PIN_IN4};
const uint8_t ENA = PIN_ENA;
const uint8_t ENB = PIN_ENB;

// 速度变量定义
int baseSpeed = DEFAULT_BASE_SPEED;
int minSpeed = DEFAULT_MIN_SPEED;
int maxSpeed = DEFAULT_MAX_SPEED;
int leftPWM = 0;
int rightPWM = 0;

void initMotors() {
    for (int i = 0; i < 4; i++) {
        pinMode(IN[i], OUTPUT);
    }
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    stopMotors();
}

void stopMotors() {
    for (int i = 0; i < 4; i++) {
        digitalWrite(IN[i], LOW);
    }
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    leftPWM = rightPWM = 0;
}

void setMotorSpeed(int left, int right) {
    left = constrain(left, minSpeed, maxSpeed);
    right = constrain(right, minSpeed, maxSpeed);
    digitalWrite(IN[0], HIGH); digitalWrite(IN[1], LOW);
    digitalWrite(IN[2], HIGH); digitalWrite(IN[3], LOW);
    analogWrite(ENA, left);
    analogWrite(ENB, right);
    leftPWM = left;
    rightPWM = right;
}