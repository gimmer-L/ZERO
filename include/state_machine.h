#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <Arduino.h>

// ===== 所有状态枚举 =====
enum SystemState {
    STATE_IDLE,
    STATE_LINE_FOLLOW,
    STATE_CALIBRATING,
    STATE_MANUAL,      // <--- 新增：手动遥控模式
};
    // 以后新增状态直接在这里添加


// 当前状态与上一状态（外部可读）
extern SystemState currentState;
extern SystemState previousState;

// 状态机初始化
void initStateMachine();

// 状态切换函数
void changeState(SystemState newState);

// 获取状态名称（用于打印）
String getStateName(SystemState state);

// ===== 每个状态的处理函数 =====
// 你只需要在 .cpp 里实现这些函数，并在 loop 里调用 stateMachineTick()
void stateIdle();
void stateLineFollow();
void stateCalibrating();
void stateManual();   // <--- 新增手动模式状态处理函数
// 新增状态时，在这里加声明，并在 .cpp 实现

// 统一状态处理入口（放在 loop 里）
void stateMachineTick();

#endif