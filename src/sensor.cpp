#include "sensor.h"
#include "config.h"

int sensorAnalog[5] = {0};
int sensorThresholds[5] = {512, 512, 512, 512, 512}; // 默认阈值，校准后覆盖
int sensorDigital[5] = {0,0,0,0,0};

void initSensors() {
    for (int i = 0; i < 5; i++) {
        pinMode(SENSOR_PINS[i], INPUT);
    }
}

void readSensors() {
    for (int i = 0; i < 5; i++) {
        // 读取模拟值
        sensorAnalog[i] = analogRead(SENSOR_PINS[i]);
        // 二值化：低于阈值 → 黑线（1），否则白底（0）
        sensorDigital[i] = (sensorAnalog[i] < sensorThresholds[i]) ? 1 : 0;
    }
}

float calculateError() {
    const int weights[5] = {-2, -1, 0, 1, 2};
    int sumWeight = 0;
    int count = 0;

    // 直接使用二值化结果 sensorDigital（已在 readSensors 中更新）
    for (int i = 0; i < 5; i++) {
        if (sensorDigital[i] == 1) {
            sumWeight += weights[i];
            count++;
        }
    }

    if (count > 0) {
        // 返回范围 -2.5 ~ 2.5（与原数字逻辑完全一致）
        return (float)sumWeight / count * 1.25;
    } else {
        // 丢线处理：根据上次误差方向推测
        extern float lastError;
        if (lastError > 0) return 2.5;
        else return -2.5;
    }
}

void calibrateSensors() {
    unsigned long whiteSum[5] = {0};
    unsigned long blackSum[5] = {0};
    const int samples = 20;

    Serial.println("=== 模拟传感器自动校准 ===");
    
    // ---------- 采样白色值 ----------
    Serial.println("请将传感器置于白色区域，5秒后开始采样...");
    delay(5000);
    Serial.println("正在采样白色值...");
    for (int i = 0; i < samples; i++) {
        for (int j = 0; j < 5; j++) {
            whiteSum[j] += analogRead(SENSOR_PINS[j]);
        }
        delay(50);
    }
    for (int j = 0; j < 5; j++) {
        whiteSum[j] /= samples;
    }

    // ---------- 采样黑色值 ----------
    Serial.println("请将传感器置于黑线上，5秒后开始采样...");
    delay(5000);
    Serial.println("正在采样黑色值...");
    for (int i = 0; i < samples; i++) {
        for (int j = 0; j < 5; j++) {
            blackSum[j] += analogRead(SENSOR_PINS[j]);
        }
        delay(50);
    }
    for (int j = 0; j < 5; j++) {
        blackSum[j] /= samples;
    }

    // ---------- 计算阈值（白+黑）/2 ----------
    Serial.println("校准结果：");
    for (int j = 0; j < 5; j++) {
        sensorThresholds[j] = (whiteSum[j] + blackSum[j]) / 2;
        Serial.print("传感器 "); Serial.print(j);
        Serial.print(" 白="); Serial.print(whiteSum[j]);
        Serial.print(" 黑="); Serial.print(blackSum[j]);
        Serial.print(" 阈值="); Serial.println(sensorThresholds[j]);
    }
    Serial.println("校准完成！");
    delay(1000);
}