#include "relay.h"

bool loadPower = false;

void Relay_Init()
{
    // Đặt mức OFF trước khi cấu hình OUTPUT
    digitalWrite(RELAY_PIN, RELAY_OFF);
    pinMode(RELAY_PIN, OUTPUT);

    loadPower = false;

    Serial.println("[RELAY] INITIALIZED - OFF");
}

void Relay_ON()
{
    if(loadPower) return;

    digitalWrite(RELAY_PIN, RELAY_ON);

    loadPower = true;

    Serial.println("[RELAY] ON");
}

void Relay_OFF()
{
    if(!loadPower) return;

    digitalWrite(RELAY_PIN, RELAY_OFF);

    loadPower = false;

    Serial.println("[RELAY] OFF");
}