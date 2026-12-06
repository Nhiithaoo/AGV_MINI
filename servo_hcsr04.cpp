#include "servo_hcsr04.h"

Servo scanServo;

float leftDistance  = -1;
float frontDistance = -1;
float rightDistance = -1;

#define SERVO_LEFT   150
#define SERVO_FRONT   90
#define SERVO_RIGHT   30

#define SERVO_WAIT_TIME  300
#define ULTRA_TIMEOUT   4000

enum SERVO_STATE
{
    MOVE_LEFT,
    WAIT_LEFT,

    MOVE_FRONT,
    WAIT_FRONT,

    MOVE_RIGHT,
    WAIT_RIGHT
};

static SERVO_STATE state = MOVE_FRONT;

static unsigned long stateTimer = 0;

static bool servoEnabled = false;


void ServoHCSR04_Init()
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    digitalWrite(TRIG_PIN, LOW);

    servoEnabled = false;

    state = MOVE_FRONT;

    Serial.println("[SERVO] INITIALIZED");
}



void ServoHCSR04_Enable(bool enable)
{
    if(enable == servoEnabled)
        return;

    servoEnabled = enable;

    if(enable)
    {
        scanServo.setPeriodHertz(50);

        scanServo.attach(SERVO_PIN, 500, 2400);

        scanServo.write(SERVO_FRONT);

        state = WAIT_FRONT;

        stateTimer = millis();

        Serial.println("[SERVO] SCAN ENABLE");
    }
    else
    {
        scanServo.detach();

        leftDistance = -1;
        frontDistance = -1;
        rightDistance = -1;

        state = MOVE_FRONT;

        Serial.println("[SERVO] SCAN DISABLE");
    }
}



float HCSR04_Read()
{
    digitalWrite(TRIG_PIN, LOW);

    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);

    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    unsigned long us = pulseIn(
        ECHO_PIN,
        HIGH,
        ULTRA_TIMEOUT
    );

    if(us == 0)
        return -1;

    float distance = us / 58.0f;

    if(distance < 2 || distance > 65)
        return -1;

    return distance;
}


void Servo_Update()
{
    if(!servoEnabled)
        return;

    unsigned long now = millis();

    switch(state)
    {

        case MOVE_LEFT:

            scanServo.write(SERVO_LEFT);

            stateTimer = now;

            state = WAIT_LEFT;

            break;


        case WAIT_LEFT:

            if(now - stateTimer >= SERVO_WAIT_TIME)
            {
                leftDistance = HCSR04_Read();

                state = MOVE_FRONT;
            }

            break;



        case MOVE_FRONT:

            scanServo.write(SERVO_FRONT);

            stateTimer = now;

            state = WAIT_FRONT;

            break;


        case WAIT_FRONT:

            if(now - stateTimer >= SERVO_WAIT_TIME)
            {
                frontDistance = HCSR04_Read();

                state = MOVE_RIGHT;
            }

            break;


        case MOVE_RIGHT:

            scanServo.write(SERVO_RIGHT);

            stateTimer = now;

            state = WAIT_RIGHT;

            break;


        case WAIT_RIGHT:

            if(now - stateTimer >= SERVO_WAIT_TIME)
            {
                rightDistance = HCSR04_Read();

                state = MOVE_LEFT;
            }

            break;
    }
}