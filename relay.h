

#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>


#define RELAY_PIN 26



#define RELAY_ON  LOW
#define RELAY_OFF HIGH


extern bool loadPower;


void Relay_Init();

void Relay_ON();

void Relay_OFF();

#endif