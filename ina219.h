#ifndef INA219_H
#define INA219_H

#include <Adafruit_INA219.h>

extern Adafruit_INA219 ina219;

extern float busVoltage;
extern float current_mA;
extern float power_mW;

extern float batteryVoltage;
extern int batteryPercent;

extern bool ina219OK;

void INA219_Init();
void INA219_Update();

#endif