#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>
#include "config.h"

void Buzzer_Init();
void Beep();
void DoubleBeep();
void TripleBeep();
void LongBeep();

#endif