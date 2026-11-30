/*
  交通灯实验（匹配你的接线图）
  红灯 D10 | 黄灯 D7 | 绿灯 D4 | 地线共地
  TM1637: VCC-5V, GND-GND, CLK-D9, DIO-D8
  紧急：D2 与 GND 拔插导线
*/

#include "TM1637.h"

const int GROUP_NUM = 26;

const int redPin = 10;
const int yellowPin = 7;
const int greenPin = 4;
const int clkPin = 9;
const int dioPin = 8;
const int intPin = 2;

const int SEC_GREEN = 5;
const int SEC_YELLOW = 2;
const int SEC_RED = 5;

TM1637 tm1637(clkPin, dioPin);

volatile bool emergency = false;
volatile unsigned long lastIrqMs = 0;

int phase = 0;   // 0绿 1黄 2红
int remain = SEC_GREEN;

void isrEmergency() {
  unsigned long now = millis();
  if (now - lastIrqMs < 200) return;
  lastIrqMs = now;
  emergency = !emergency;
}

void allLightOff() {
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);
}

void setPhase(int p) {
  phase = p;
  allLightOff();
  if (p == 0) {
    remain = SEC_GREEN;
    digitalWrite(greenPin, HIGH);
  } else if (p == 1) {
    remain = SEC_YELLOW;
    digitalWrite(yellowPin, HIGH);
  } else {
    remain = SEC_RED;
    digitalWrite(redPin, HIGH);
  }
}

void showCountdown(int sec) {
  int g = GROUP_NUM;
  if (sec < 0) sec = 0;
  tm1637.display(0, g / 10);
  tm1637.display(1, g % 10);
  tm1637.display(2, sec / 10);
  tm1637.display(3, sec % 10);
  tm1637.point(POINT_ON);
}

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(intPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(intPin), isrEmergency, CHANGE);

  Serial.begin(9600);
  Serial.print("Group: ");
  Serial.println(GROUP_NUM);

  tm1637.init();
  tm1637.set(2);

  setPhase(0);
  showCountdown(remain);
}

void loop() {
  if (emergency) {
    allLightOff();
    digitalWrite(redPin, HIGH);
    showCountdown(0);
    Serial.print("EMERGENCY Group ");
    Serial.println(GROUP_NUM);
    delay(300);
    digitalWrite(redPin, LOW);
    delay(300);
    return;
  }

  showCountdown(remain);
  delay(1000);
  remain--;

  if (remain < 0) {
    if (phase == 0) setPhase(1);
    else if (phase == 1) setPhase(2);
    else setPhase(0);
  }
}
