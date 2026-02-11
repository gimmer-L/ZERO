#include "sensor.h"
#include "config.h"

int sensorDigital[5] = {0,0,0,0,0};

void initSensors() {
    for (int i = 0; i < 5; i++) {
        pinMode(SENSOR_PINS[i], INPUT);
    }
}

void readSensors() {
    for (int i = 0; i < 5; i++) {
        sensorDigital[i] = digitalRead(SENSOR_PINS[i]);
    }
}

float calculateError() {
    const int weights[5] = {-2, -1, 0, 1, 2};
    int sumWeight = 0;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (sensorDigital[i] == 1) {  // 假设1代表检测到黑线
            sumWeight += weights[i];
            count++;
        }
    }
    if (count > 0) {
        return (float)sumWeight / count;
    } else {
        // 丢线：返回上次误差并限幅
        extern float lastError;
        float fallback = lastError * 1.5;
        if (fallback > 2.5) fallback = 2.5;
        if (fallback < -2.5) fallback = -2.5;
        return fallback;
    }
}

void calibrateSensors() {
    Serial.println("=== 数字传感器校准 ===");
    Serial.println("请将每个传感器放在白纸和黑线交界处");
    Serial.println("调节电位器直到指示灯刚好改变状态");
    for (int i = 0; i < 5; i++) {
        Serial.print("调节传感器 "); Serial.println(i);
        Serial.println("调节后按任意键继续...");
        while (!Serial.available()) delay(100);
        Serial.read();
    }
    Serial.println("校准完成！");
}