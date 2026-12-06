#ifndef AGV_BLYNK_H
#define AGV_BLYNK_H

#include <Arduino.h>
#include "config.h"

extern bool manualMode;
extern bool lineFastMode;
extern bool blynkStopHold;

extern int joyX;
extern int joyY;

void Blynk_Init();
void Blynk_Update();
void Blynk_SendValue(int pin,float value);

#endif