#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

// 模拟原始值（0~1023）
extern int sensorAnalog[5];
// 每个传感器的黑白阈值（校准后自动计算）
extern int sensorThresholds[5];
// 二值化结果（1=黑线，0=白底），兼容旧代码
extern int sensorDigital[5];

// 初始化传感器引脚
void initSensors();

// 读取5路模拟值（存入 sensorAnalog），同时计算 sensorDigital
void readSensors();

// 根据模拟值计算偏差（-2.5 ~ 2.5）
float calculateError();

// 模拟量自动校准（白/黑采样，计算阈值）
void calibrateSensors();

#endif