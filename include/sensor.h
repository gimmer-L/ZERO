#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

// 传感器原始值和数字值
extern int sensorDigital[5];

// 初始化传感器引脚
void initSensors();

// 读取所有传感器数字值
void readSensors();

// 根据传感器状态计算偏移误差（-2.5 ~ 2.5）
float calculateError();

// 数字传感器校准（手动调电位器）
void calibrateSensors();

#endif