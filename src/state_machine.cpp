#include "state_machine.h"
#include "motor.h"
#include "pid.h"
#include "sensor.h"

SystemState currentState = STATE_IDLE;
SystemState previousState = STATE_IDLE;

void initStateMachine() {
    currentState = STATE_IDLE;
    previousState = STATE_IDLE;
}

void changeState(SystemState newState) {
    previousState = currentState;
    currentState = newState;
    
    Serial.print("状态切换: ");
    Serial.print(getStateName(previousState));
    Serial.print(" -> ");
    Serial.println(getStateName(newState));

    // 进入新状态时的初始化动作
    switch (newState) {
        case STATE_IDLE:
            stopMotors();
            resetPID();
            break;
        case STATE_LINE_FOLLOW:
            Serial.println("开始循迹模式");
            break;
        case STATE_CALIBRATING:
            Serial.println("开始传感器校准");
            stopMotors();
            break;
    }
}

String getStateName(SystemState state) {
    switch (state) {
        case STATE_IDLE:        return "空闲";
        case STATE_LINE_FOLLOW: return "循迹";
        case STATE_CALIBRATING: return "校准";
        default:               return "未知";
    }
}

// ---------- 状态处理函数实现 ----------
void stateIdle() {
    // 空闲状态什么都不做
}

void stateLineFollow() {
    readSensors();
    error = calculateError();
    PIDoutput = computePID(error);
    setMotorSpeed(baseSpeed + PIDoutput, baseSpeed - PIDoutput);
}

void stateCalibrating() {
    calibrateSensors();
    changeState(STATE_IDLE);  // 校准完成后自动回到空闲
}

// ---------- 统一调度入口 ----------
void stateMachineTick() {
    switch (currentState) {
        case STATE_IDLE:
            stateIdle();
            break;
        case STATE_LINE_FOLLOW:
            stateLineFollow();
            break;
        case STATE_CALIBRATING:
            stateCalibrating();
            break;
        case STATE_MANUAL:        
            stateManual(); 
            break;
        // 以后新增状态，在这里加 case
    }
}
void stateManual() {
    // 手动模式下不需要自动执行任何动作
    // 电机速度完全由串口命令直接设置，这里留空即可
    // 也可以加一个很小的延时，什么都不做
    delay(1);
}