#ifndef TOUCH_H
#define TOUCH_H

#include <Arduino.h>

#define TOUCH_PIN 27

extern bool sleepMode;
extern bool agvStarted;

enum TOUCH_STATE
{
    TOUCH_IDLE,
    TOUCH_COUNTDOWN,
    TOUCH_LINE_SCAN,
    TOUCH_RUNNING
};

extern TOUCH_STATE touchState;

void Touch_Init();
void Touch_Update();

#endif