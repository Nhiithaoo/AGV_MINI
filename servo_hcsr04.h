#ifndef SERVO_HCSR04_H
#define SERVO_HCSR04_H

#include <Arduino.h>
#include <ESP32Servo.h>

#include "config.h"

extern Servo scanServo;

extern float leftDistance;
extern float frontDistance;
extern float rightDistance;

void ServoHCSR04_Init();

void ServoHCSR04_Enable(bool enable);

void Servo_Update();

float HCSR04_Read();

#endif