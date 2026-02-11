#include <Arduino.h>

//定义电机
const int IN[4]={8,9,12,13};
const int ENA=10;
const int ENB=11;
int baseSpeed=150;
int minSpeed=55;
int maxSpeed=255;
int leftPWM=0;
int rightPWM=0;

//定义红外传感器
const int sensorNumber[5]={A0,A1,A2,A3,A4};
//float sensorValue[5];
int sensorDigital[5];
//float sensorThresholds[5]={512,512,512,512,512};

//定义PID参数
float Kp=10;
float Ki=0.02;
float Kd=15;
float lastError=0;
float integral=0;

float error=0;
const float minError=-2.5;
const float maxError=2.5;
float PIDoutput=0;

enum SystemState {
  STATE_IDLE,
  STATE_LINE_FOLLOW,
  STATE_CALIBRATING
};//通过enum创建变量类型SystemState

SystemState currentState=STATE_IDLE;//将IDLE赋值给当前状态
SystemState previousState=STATE_IDLE;//将IDLE赋值给先前状态

//定义串口通信
String inputString="";//
bool commandReady=false;

bool debugMode=true;//串口调试开关
unsigned long lastPrintTime=0;//上次打印时间
const unsigned long printInterval=200;//打印间隔（毫秒）*/


void initMotors();
void stopMotors();
void changeState(SystemState newState);
String getStateName(SystemState state);
void stateLineFollow();
void calibrateSensors();
void handleSerialInput();
void processCommand(String cmd);
void printDebugInfo();



void setup() {
  Serial.begin(115200);
  initMotors();//调用电机初始化函数

  for(int i=0;i<5;i++){
    pinMode(sensorNumber[i],INPUT);
  }//初始化红外传感器
  
  Serial.println("初始化完成");
  Serial.println("通用调参指令:");
  Serial.println("1. 设置PID: kp=值 / ki=值 / kd=值");
  Serial.println("2. 设置速度: base=值 / min=值 / max=值");
  Serial.println("3. 模式切换: calibrate(校准),start(寻线),stop(停止)");
  Serial.println("4. 开关调试: debug on / debug off");


  inputString.reserve(200);//为串口字符串预留内存空间

  //calibrateSensors();
  Serial.println("机魂大悦！！！");
  delay(3000);
}



void loop() {
  handleSerialInput();
  
  switch(currentState){
    case STATE_IDLE:
     break;
    case STATE_LINE_FOLLOW:
     stateLineFollow();//调用巡线函数
     break;
    case STATE_CALIBRATING:
     calibrateSensors();//调用阈值校准函数
     changeState(STATE_IDLE);//调用状态改变函数
     break;
  }

  if(debugMode&&millis()-lastPrintTime>printInterval){
    if(currentState==STATE_LINE_FOLLOW){
      printDebugInfo();
    }
    lastPrintTime=millis();
  }
  delay(10);//循环延迟
}
  
//一、处理串口输入
//1.处理命令
void handleSerialInput() {
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'||c=='\r'){
      if(inputString.length()>0){
        commandReady=true;
      }
    }else {
      inputString+=c;
    }
  }
  if (commandReady){
    processCommand(inputString);
    inputString="";
    commandReady=false;
  }
}
//2.执行命令
void processCommand(String cmd){
  cmd.trim();
  if(cmd.length()==0) return;
  Serial.print(">");
  Serial.println(cmd);
  if(cmd=="stop"||cmd=="idle"){
    changeState(STATE_IDLE);
  }
  else if (cmd=="start"||cmd=="follow"){
    changeState(STATE_LINE_FOLLOW);
  }
  else if(cmd=="calibrate"||cmd=="jiaozhun"){
    changeState(STATE_CALIBRATING);
  }
  else if(cmd.startsWith("kp=")||cmd.startsWith("KP=")){
    Kp=cmd.substring(3).toFloat();
    Serial.print("Kp设置为:");
    Serial.println(Kp,2);    
  }
  else if(cmd.startsWith("ki=")||cmd.startsWith("KI=")){
    Ki=cmd.substring(3).toFloat();
    Serial.print("Ki设置为:");
    Serial.println(Ki,4);
  }
  else if(cmd.startsWith("Kd=")||cmd.startsWith("KD=")){
    Kd=cmd.substring(3).toFloat();
    Serial.print("Kd设置为:");
    Serial.println(Kd,2);
  }
  else if(cmd.startsWith("base=")){
    baseSpeed=cmd.substring(5).toInt();
    baseSpeed=constrain(baseSpeed,60,255);
    Serial.print("基准速度设置为:");
    Serial.println(baseSpeed);
  }
  else if(cmd.startsWith("min=")){
    minSpeed=cmd.substring(4).toInt();
    minSpeed=constrain(minSpeed,60,255);
    Serial.print("最小速度设置为：");
    Serial.println(minSpeed);
  }
  else if(cmd.startsWith("max=")){
    maxSpeed=cmd.substring(4).toInt();
    maxSpeed=constrain(maxSpeed,60,255);
    Serial.print("最大速度设置为：");
    Serial.println(maxSpeed);
  }
  else if (cmd == "debug on") {
    debugMode = true;
    Serial.println("调试模式开启");
  }
  else if (cmd == "debug off") {
    debugMode = false;
    Serial.println("调试模式关闭");
  }
  /*else if (cmd == "status") {
    printStatus();//还没写吧
  }
  else if (cmd == "help") {
    printHelp();//没写
  }
  else if (cmd == "reset") {
    resetSystem();//没写
  }*/
  else {
    Serial.print("未知命令: ");
    Serial.println(cmd);
    //Serial.println("输入 'help' 查看可用命令");
  }
}

void printDebugInfo() {
  Serial.print("传感器: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(sensorDigital[i]);
  }
  Serial.print(" | 误差: ");
  Serial.print(error, 2);
  Serial.print(" | PID输出: ");
  Serial.print(PIDoutput, 1);
  Serial.print(" | 左轮PWM: ");
  Serial.print(leftPWM);
  Serial.print(" 右轮PWM: ");
  Serial.println(rightPWM);
  Serial.print("PID参数: Kp=");
  Serial.print(Kp, 2);
  Serial.print(" Ki=");
  Serial.print(Ki, 4);
  Serial.print(" Kd=");
  Serial.println(Kd, 2);
}


//二、状态机
  //1、状态转换
void changeState(SystemState newState){
  previousState=currentState;
  currentState=newState;
  Serial.print("状态切换: ");
  Serial.print(getStateName(previousState));
  Serial.print(" -> ");
  Serial.println(getStateName(newState));

  switch(newState){
    case STATE_IDLE:
      stopMotors();
      error=0;
      integral=0;
      lastError=0;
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
  //2、状态名称对应
String getStateName(SystemState state){
  switch(state){
    case STATE_IDLE: return "空闲";
    case STATE_LINE_FOLLOW: return "循迹";
    case STATE_CALIBRATING: return "校准";
    default: return "未知";
  }
}
  //3、停止状态
void stopMotors(){
  for(int i=0;i<4;i++){
    digitalWrite(IN[i],LOW);
  }
  analogWrite(ENA,0);
  analogWrite(ENB,0);
  leftPWM=0;
  rightPWM=0;
}

void initMotors(){
  for(int i=0;i<4;i++){
    pinMode(IN[i],OUTPUT);
  }
  pinMode(ENA,OUTPUT);
  pinMode(ENB,OUTPUT);
  stopMotors();
}
  //4、寻线状态
void stateLineFollow(){
   //（1）读取传感器状态
  for(int i=0;i<5;i++){
   sensorDigital[i]=digitalRead(sensorNumber[i]);
  } 
   //（2）计算位置误差
  int weight[5]={-2,-1,0,1,2};
  int weighting=0;
  int sensorCount=0;
  for(int i=0;i<5;i++){
    if(sensorDigital[i]==1){
      weighting+=weight[i];
      sensorCount++;
    }
  }
  if(sensorCount>0){
    error=(float)weighting/sensorCount;
  }
  else{
    error=lastError*1.5;
    constrain(error,minError,maxError);
  }
   //（3）PID计算
  float P=Kp*error;
  integral+=error;
  float difference=error-lastError;
  if(integral>100)integral=100;
  if(integral<-100)integral=-100;
  float I=Ki*integral;
  float D=Kd*difference;
  PIDoutput=P+I+D;
  lastError=error;

   //（4）控制电机
  int leftSpeed=baseSpeed+PIDoutput;
  int rightSpeed=baseSpeed-PIDoutput;
  leftSpeed = constrain(leftSpeed, minSpeed, maxSpeed);
  rightSpeed = constrain(rightSpeed, minSpeed, maxSpeed);
  leftPWM = leftSpeed;
  rightPWM = rightSpeed;
  
  digitalWrite(IN[0], HIGH);
  digitalWrite(IN[1], LOW);
  digitalWrite(IN[2], HIGH);
  digitalWrite(IN[3], LOW);
  analogWrite(ENA,leftSpeed);
  analogWrite(ENB,rightSpeed);
}

void calibrateSensors(){
  Serial.println("=== 数字传感器校准 ===");
  Serial.println("请将每个传感器放在白纸和黑线交界处");
  Serial.println("调节电位器直到指示灯刚好改变状态");
  Serial.println("按顺序调节5个传感器...");
  
  for(int i = 0; i < 5; i++) {
    Serial.print("调节传感器 ");
    Serial.println(i);
    Serial.println("调节后按任意键继续...");
    
    while(!Serial.available()) {
      delay(100);
    }
    Serial.read(); // 清除按键
  }
  Serial.println("校准完成！");
  delay(1000);
}


/*  //5、(原模拟)红外校准状态
void calibrateSensors(){
  int whiteValues[5]={0};
  int blackValues[5]={0};
  Serial.println("开始校准红外传感器");
  Serial.println("请放置小车到白色区域(5秒后开始读取)");
  delay(5000);
  Serial.println("正在读取白色值...");
  for(int i=0;i<10;i++){
    for(int j=0;j<5;j++){
      whiteValues[j]+=analogRead(sensorNumber[j]);
    }
    delay(50);
  }
  for(int i=0;i<5;i++){
    whiteValues[i]=whiteValues[i]/10;
    Serial.print("传感器");
    Serial.print(i);
    Serial.print("白色阈值:");
    Serial.println(whiteValues[i]);
  }

  Serial.println("请放置小车到黑色区域(5秒后开始读取)");
  delay(5000);
  Serial.println("正在读取黑色值...");
  for(int i=0;i<10;i++){
    for(int j=0;j<5;j++){
      blackValues[j]+=analogRead(sensorNumber[j]);
    }
    delay(50);
  }

  for(int i=0;i<5;i++){
    blackValues[i]=blackValues[i]/10;
    Serial.print("传感器");
    Serial.print(i);
    Serial.print("黑色阈值:");
    Serial.println(blackValues[i]);
  }

  for(int i=0;i<5;i++){
    sensorThresholds[i]=(whiteValues[i]+blackValues[i])/2;
    Serial.print("传感器 ");
    Serial.println(i);
    Serial.print(":");
    Serial.println(sensorThresholds[i]);
  }
  Serial.println("校准完成");
  delay(1000);
}



 ========== 新增：电机测试函数 ==========
void testMotors() {
  // 先停止当前控制
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  
  Serial.println("左轮测试...");
  for(int i = 100; i <= 200; i += 50) {
    analogWrite(ENA, i);
    Serial.print("左轮速度: "); Serial.println(i);
    delay(500);
  }
  analogWrite(ENA, 0);
  
  Serial.println("右轮测试...");
  for(int i = 100; i <= 200; i += 50) {
    analogWrite(ENB, i);
    Serial.print("右轮速度: "); Serial.println(i);
    delay(500);
  }
  analogWrite(ENB, 0);
  
  Serial.println("电机测试完成");
  delay(1000);
}
========== 新增结束 ==========*/
