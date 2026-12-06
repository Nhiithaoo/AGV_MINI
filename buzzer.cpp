#include "buzzer.h"

void Buzzer_Init()
{
    pinMode(BUZZER_PIN,OUTPUT);
    digitalWrite(BUZZER_PIN,LOW);
}

void Beep()
{
    digitalWrite(BUZZER_PIN,HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN,LOW);
}

void DoubleBeep()
{
    for(int i=0;i<2;i++)
    {
        digitalWrite(BUZZER_PIN,HIGH);
        delay(100);
        digitalWrite(BUZZER_PIN,LOW);
        delay(100);
    }
}

void TripleBeep()
{
    for(int i=0;i<3;i++)
    {
        digitalWrite(BUZZER_PIN,HIGH);
        delay(100);
        digitalWrite(BUZZER_PIN,LOW);
        delay(100);
    }
}

void LongBeep()
{
    digitalWrite(BUZZER_PIN,HIGH);
    delay(500);
    digitalWrite(BUZZER_PIN,LOW);
}