#ifndef COMMAND_H
#define COMMAND_H

#include <Arduino.h>

// 调试开关
extern bool debugMode;

// 串口命令处理初始化
void initCommand();

// 必须在 loop 中反复调用
void handleSerialInput();

// 打印调试信息
void printDebugInfo();

#endif