#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ========== 电机引脚 ==========
const uint8_t PIN_IN1 = 8;
const uint8_t PIN_IN2 = 9;
const uint8_t PIN_IN3 = 12;
const uint8_t PIN_IN4 = 13;
const uint8_t PIN_ENA = 10;
const uint8_t PIN_ENB = 11;

// ========== 传感器引脚 ==========
const uint8_t SENSOR_PINS[5] = {A0, A1, A2, A3, A4};

// ========== 默认PID参数 ==========
const float DEFAULT_KP = 10.0;
const float DEFAULT_KI = 0.02;
const float DEFAULT_KD = 15.0;

// ========== 速度限制 ==========
const int DEFAULT_BASE_SPEED = 150;
const int DEFAULT_MIN_SPEED = 55;
const int DEFAULT_MAX_SPEED = 255;

// ========== 调试设置 ==========
const unsigned long DEBUG_PRINT_INTERVAL = 200; // ms

#endif