#ifndef OLED_H
#define OLED_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"


extern Adafruit_SSD1306 display;



void OLED_Init();

void OLED_Boot();

void OLED_Main(
    float voltage,
    float current,
    int battery
);

void OLED_Status(
    String mode,
    String stmAgv,
    String stmCharge
);

void OLED_Message(String text);

#endif