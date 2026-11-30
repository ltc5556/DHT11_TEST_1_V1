#include <TM1637.h>

// Modified RTCtester for lab:
// - Serial prints group number first
// - TM1637 shows "组号:分钟" as GG:MM
// - Pin 6 PWM breathing LED
#include "TM1637.h"
#include "RTClib.h"

#define GROUP_NUM 26

#define CLK 10
#define DIO 9
#define LEDPIN 6   // PWM pin (3/5/6/9/10/11). 9/10 used by TM1637 -> use 6

TM1637 tm1637(CLK, DIO);
RTC_DS1307 RTC;
int8_t TimeDisp[] = {0xff, 0xff, 0xff, 0xff};

void breatheOnce(int stepDelayMs) {
  for (int v = 0; v <= 255; v++) {
    analogWrite(LEDPIN, v);
    delay(stepDelayMs);
  }
  for (int v = 255; v >= 0; v--) {
    analogWrite(LEDPIN, v);
    delay(stepDelayMs);
  }
}

void setup() {
  pinMode(LEDPIN, OUTPUT);
  Serial.begin(9600);
  if (!RTC.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  if (!RTC.isrunning()) {
    Serial.println("RTC is NOT running!");
    RTC.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  tm1637.init();
  tm1637.set(2);
  tm1637.display(0, 10);
  tm1637.display(1, 11);
  tm1637.display(2, 12);
  tm1637.display(3, 13);
  delay(3000);
}

int minute, second;
unsigned char ClockPoint = 1;

void loop() {
  DateTime theTime = RTC.now();
  second = theTime.second();
  minute = theTime.minute();

  Serial.print("Group: ");
  Serial.print(GROUP_NUM);
  Serial.print("  Time: ");
  Serial.print(theTime.hour());
  Serial.print(":");
  Serial.print(minute);
  Serial.print(":");
  Serial.println(second);

  int g = GROUP_NUM;
  if (g < 0) g = 0;
  if (g > 99) g = 99;
  TimeDisp[0] = g / 10;
  TimeDisp[1] = g % 10;
  TimeDisp[2] = minute / 10;
  TimeDisp[3] = minute % 10;

  tm1637.display(0, TimeDisp[0]);
  tm1637.display(1, TimeDisp[1]);
  tm1637.display(2, TimeDisp[2]);
  tm1637.display(3, TimeDisp[3]);

  ClockPoint = (~ClockPoint) & 0x01;
  if (ClockPoint) tm1637.point(POINT_ON);
  else tm1637.point(POINT_OFF);

  // Breathing light: one fade-in/out cycle (~1s)
  breatheOnce(2);
}
