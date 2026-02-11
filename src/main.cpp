#include <Arduino.h>
#include "config.h"
#include "motor.h"
#include "pid.h"
#include "sensor.h"
#include "state_machine.h"
#include "command.h"

void setup() {
    Serial.begin(115200);
    
    initMotors();
    initSensors();
    initStateMachine();
    initCommand();

    Serial.println("====== 智能小车 V2.0 ======");
    Serial.println("可用命令:kp, ki, kd, base, min, max, debug, start, stop, calibrate");
    Serial.println("示例:kp=10  或  kp10");
    Serial.println("机魂大悦！！！");
    
    // 自动进入空闲状态
    changeState(STATE_IDLE);
}

void loop() {
    handleSerialInput();   // 串口命令处理
    stateMachineTick();    // 状态机处理
    delay(10);
}