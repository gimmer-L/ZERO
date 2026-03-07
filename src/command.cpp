#include "command.h"
#include "config.h"
#include "state_machine.h"
#include "pid.h"
#include "motor.h"
#include "sensor.h"


bool debugMode = true;
static String inputString = "";
static bool commandReady = false;
static unsigned long lastPrintTime = 0;

// ===== 命令表结构 =====
typedef struct {
    const char* name;          // 命令字符串（如 "kp"）
    void (*handler)(String);   // 处理函数
} CommandEntry;

// 命令处理函数前向声明
static void cmdSetKp(String param);
static void cmdSetKi(String param);
static void cmdSetKd(String param);
static void cmdSetBase(String param);
static void cmdSetMin(String param);
static void cmdSetMax(String param);
static void cmdDebug(String param);
static void cmdForward(String param);
static void cmdBackward(String param);
static void cmdLeft(String param);
static void cmdRight(String param);

// 以后新增命令在这里加声明

// ===== 命令表（核心！新增命令只需在这里加一行）=====
static const CommandEntry commandTable[] = {
    {"kp",       cmdSetKp},
    {"ki",       cmdSetKi},
    {"kd",       cmdSetKd},
    {"base",     cmdSetBase},
    {"min",      cmdSetMin},
    {"max",      cmdSetMax},
    {"debug",    cmdDebug},
    {"forward",  cmdForward},
    {"backward", cmdBackward},
    {"left",     cmdLeft},
    {"right",    cmdRight},
    {"stop",     [](String){ changeState(STATE_IDLE); }},
    {"idle",     [](String){ changeState(STATE_IDLE); }},
    {"start",    [](String){ changeState(STATE_LINE_FOLLOW); }},
    {"follow",   [](String){ changeState(STATE_LINE_FOLLOW); }},
    {"calibrate",[](String){ changeState(STATE_CALIBRATING); }},
    {"jiaozhun", [](String){ changeState(STATE_CALIBRATING); }},
};
static const int commandCount = sizeof(commandTable) / sizeof(CommandEntry);

void initCommand() {
    inputString.reserve(64);
}

// ---------- 命令处理函数实现 ----------
static void cmdSetKp(String param) {
    Kp = param.toFloat();
    Serial.print("Kp = "); Serial.println(Kp, 2);
}
static void cmdSetKi(String param) {
    Ki = param.toFloat();
    Serial.print("Ki = "); Serial.println(Ki, 4);
}
static void cmdSetKd(String param) {
    Kd = param.toFloat();
    Serial.print("Kd = "); Serial.println(Kd, 2);
}
static void cmdSetBase(String param) {
    baseSpeed = param.toInt();
    baseSpeed = constrain(baseSpeed, 60, 255);
    Serial.print("baseSpeed = "); Serial.println(baseSpeed);
}
static void cmdSetMin(String param) {
    minSpeed = param.toInt();
    minSpeed = constrain(minSpeed, 60, 255);
    Serial.print("minSpeed = "); Serial.println(minSpeed);
}
static void cmdSetMax(String param) {
    maxSpeed = param.toInt();
    maxSpeed = constrain(maxSpeed, 60, 255);
    Serial.print("maxSpeed = "); Serial.println(maxSpeed);
}
static void cmdDebug(String param) {
    param.toLowerCase();
    if (param == "on")  { debugMode = true;  Serial.println("调试开启"); }
    if (param == "off") { debugMode = false; Serial.println("调试关闭"); }
}
// 以后新增命令的函数写在这里

// ---------- 串口接收与命令分发 ----------
void handleSerialInput() {
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (inputString.length() > 0) {
                commandReady = true;
            }
        } else {
            inputString += c;
        }
    }

    if (commandReady) {
        inputString.trim();
        if (inputString.length() > 0) {
            Serial.print("> "); 
            Serial.println(inputString);
            
            // 查找命令表
            bool found = false;
            for (int i = 0; i < commandCount; i++) {
                if (inputString.startsWith(commandTable[i].name)) {
                    // 提取参数（去掉命令名和可能的 '='）
                    String param = inputString.substring(strlen(commandTable[i].name));
                    param.replace("=", "");  // 允许 kp=10 或 kp10
                    param.trim();
                    commandTable[i].handler(param);
                    found = true;
                    break;
                }
            }
            if (!found) {
                Serial.print("未知命令: "); 
                Serial.println(inputString);
            }
        }
        inputString = "";
        commandReady = false;
    }

    // 调试信息定时打印
    if (debugMode && currentState == STATE_LINE_FOLLOW) {
        if (millis() - lastPrintTime > DEBUG_PRINT_INTERVAL) {
            printDebugInfo();
            lastPrintTime = millis();
        }
    }
}

void printDebugInfo() {
    Serial.print("传感器: ");
    for (int i = 0; i < 5; i++) Serial.print(sensorDigital[i]);
    Serial.print(" | 误差: "); Serial.print(error, 2);
    Serial.print(" | PID: "); Serial.print(PIDoutput, 1);
    Serial.print(" | 左PWM: "); Serial.print(leftPWM);
    Serial.print(" 右PWM: "); Serial.println(rightPWM);
    Serial.print("PID参数 Kp="); Serial.print(Kp,2);
    Serial.print(" Ki="); Serial.print(Ki,4);
    Serial.print(" Kd="); Serial.println(Kd,2);
}


// ===== 手动遥控命令实现 =====
static void cmdForward(String param) {
    int speed = baseSpeed;  // 使用当前基准速度
    if (param.length() > 0) {
        speed = param.toInt();  // 允许 forward=200 指定速度
        speed = constrain(speed, minSpeed, maxSpeed);
    }
    setMotorSpeed(speed, speed);   // 两轮同速前进
    changeState(STATE_MANUAL);     // 切换到手动模式
    Serial.print("前进，速度="); Serial.println(speed);
}

static void cmdBackward(String param) {
    int speed = baseSpeed;
    if (param.length() > 0) {
        speed = param.toInt();
        speed = constrain(speed, minSpeed, maxSpeed);
    }
    setMotorSpeed(-speed, -speed); // 两轮同速后退
    changeState(STATE_MANUAL);
    Serial.print("后退，速度="); Serial.println(speed);
}

static void cmdLeft(String param) {
    int speed = baseSpeed;
    if (param.length() > 0) {
        speed = param.toInt();
        speed = constrain(speed, minSpeed, maxSpeed);
    }
    // 原地左转：左轮后退，右轮前进
    setMotorSpeed(-speed, speed);
    changeState(STATE_MANUAL);
    Serial.print("左转，速度="); Serial.println(speed);
}

static void cmdRight(String param) {
    int speed = baseSpeed;
    if (param.length() > 0) {
        speed = param.toInt();
        speed = constrain(speed, minSpeed, maxSpeed);
    }
    // 原地右转：左轮前进，右轮后退
    setMotorSpeed(speed, -speed);
    changeState(STATE_MANUAL);
    Serial.print("右转，速度="); Serial.println(speed);
}