#include "touch.h"
#include "relay.h"
#include "uart.h"
#include "agv_blynk.h"
#include "mp3.h"

bool sleepMode = true;
bool agvStarted = false;
extern bool goSent;
TOUCH_STATE touchState = TOUCH_IDLE;

static unsigned long touchTimer = 0;

void Touch_Init()
{
    pinMode(TOUCH_PIN, INPUT);

    sleepMode = true;
    agvStarted = false;

    touchState = TOUCH_IDLE;

    UART_SendForce("<STOP>");

    Relay_OFF();

    Serial.println("[TOUCH] READY");
}


void Touch_Update()
{
    static bool lastRawState = false;
    static bool stableState = false;
    static unsigned long debounceTimer = 0;

    unsigned long now = millis();

    bool currentState = digitalRead(TOUCH_PIN);

    // Chống dội cảm biến
    if(currentState != lastRawState)
    {
        lastRawState = currentState;
        debounceTimer = now;
    }

    // Chỉ chấp nhận trạng thái ổn định sau 50ms
    if(now - debounceTimer >= 50)
    {
        if(currentState != stableState)
        {
            stableState = currentState;

            // Chỉ xử lý cạnh HIGH
            if(stableState)
            {
                if(touchState == TOUCH_IDLE)
                {
                    Serial.println("[TOUCH] START");

                    sleepMode = false;
                    agvStarted = false;

                    Relay_ON();

                    UART_SendForce("<STOP>");

                    touchTimer = now;

                    touchState = TOUCH_COUNTDOWN;
                }
                else
                {
                    Serial.println("[TOUCH] STOP");

                    UART_SendForce("<STOP>");

                    Relay_OFF();

                    sleepMode = true;
                    agvStarted = false;

                    joyX = 0;
                    joyY = 0;

                    goSent = false;

                    MP3_Schedule(MP3_PAUSE, 8, 1000);

                    touchState = TOUCH_IDLE;
                }
            }
        }
    }

    // COUNTDOWN
    if(touchState == TOUCH_COUNTDOWN)
    {
        if(now - touchTimer >= 2000)
        {
            Serial.println("[TOUCH] LINE SCAN");

            UART_SendForce("<SCAN>");

            touchTimer = now;

            touchState = TOUCH_LINE_SCAN;
        }
    }

    // START LINE FOLLOW
    if(touchState == TOUCH_LINE_SCAN)
    {
        if(now - touchTimer >= 1000)
        {
            Serial.println("[TOUCH] AGV START");

            if(lineFastMode)
            {
                UART_SendForce("<AUTO_FAST>");
            }
            else
            {
                UART_SendForce("<AUTO_SLOW>");
            }

            UART_SendForce("<GO>");

            agvStarted = true;
            goSent = true;

            MP3_Schedule(MP3_AUTO, 6, 1000);

            touchState = TOUCH_RUNNING;
        }
    }
}