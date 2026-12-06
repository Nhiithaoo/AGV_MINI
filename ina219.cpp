#include "config.h"
#include "ina219.h"
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

float busVoltage = 0;
float current_mA = 0;
float power_mW = 0;

float batteryVoltage = 0;
int batteryPercent = 0;

bool ina219OK = false;


void INA219_Init()
{
    ina219OK = ina219.begin();

    if (ina219OK)
    {
        Serial.println("INA219 OK");
    }
    else
    {
        Serial.println("INA219 ERROR");
    }
}


void INA219_Update()
{
    if (!ina219OK)
    {
        batteryVoltage = 0;
        current_mA = 0;
        power_mW = 0;
        batteryPercent = 0;
        return;
    }

    busVoltage = ina219.getBusVoltage_V();
    current_mA = ina219.getCurrent_mA();
    power_mW = ina219.getPower_mW();

    batteryVoltage = busVoltage;

    // PIN 3S
    // 12.6V = 100%
    // 9.0V  = 0%


    if (batteryVoltage >= 12.6)
    {
        batteryPercent = 100;
    }
    else if (batteryVoltage <= 9.0)
    {
        batteryPercent = 0;
    }
    else
    {
        batteryPercent =
            (int)((batteryVoltage - 9.0) * 100.0 / 3.6);
    }


    if (batteryPercent > 100)
        batteryPercent = 100;

    if (batteryPercent < 0)
        batteryPercent = 0;

    Serial.print("INA219 | V=");
    Serial.print(batteryVoltage, 3);

    Serial.print("V | I=");
    Serial.print(current_mA, 2);

    Serial.print("mA | BAT=");
    Serial.print(batteryPercent);

    Serial.println("%");
}