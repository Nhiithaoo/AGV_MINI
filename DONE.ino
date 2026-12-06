#include "config.h"
#include "oled.h"
#include "ina219.h"
#include "rgb.h"
#include "buzzer.h"
#include "uart.h"
#include "servo_hcsr04.h"
#include "agv_blynk.h"
#include "relay.h"
#include "touch.h"
#include "mp3.h"

enum AGV_STATE
{
    RUN_LINE,
    WAIT_OBSTACLE,
    AVOID
};

AGV_STATE agvState = RUN_LINE;

unsigned long obstacleTimer = 0;
unsigned long avoidTimer = 0;

unsigned long oledTimer = 0;
unsigned long inaTimer = 0;
unsigned long printTimer = 0;
unsigned long rgbTimer = 0;

bool goSent = false;



static unsigned long startupTimer = 0;

static bool startupAudioDone = false;



static bool obstacleWarningSent = false;

static bool obstacleWasDetected = false;

static uint8_t clearCounter = 0;

#define OBSTACLE_WARNING_DISTANCE 50
#define OBSTACLE_CLEAR_DISTANCE  55
#define OBSTACLE_STOP_DISTANCE   15


void Obstacle_Update(unsigned long now)
{
    if(!loadPower ||
       !agvStarted ||
       manualMode ||
       sleepMode ||
       blynkStopHold)
    {
        return;
    }


    if(frontDistance > 0 &&
       frontDistance <= OBSTACLE_WARNING_DISTANCE)
    {
        clearCounter = 0;

        obstacleWasDetected = true;

        if(!obstacleWarningSent)
        {
            obstacleWarningSent = true;

            MP3_ObstacleWarning(frontDistance);

            Serial.print("[OBSTACLE] WARNING: ");

            Serial.print(frontDistance);

            Serial.println(" CM");
        }
    }

    if(obstacleWasDetected &&
       frontDistance > OBSTACLE_CLEAR_DISTANCE)
    {
        clearCounter++;

        if(clearCounter >= 3)
        {
            obstacleWasDetected = false;

            obstacleWarningSent = false;

            clearCounter = 0;

            if(agvState == RUN_LINE)
            {
                MP3_ObstacleClear();
            }

            Serial.println("[OBSTACLE] CLEAR");
        }
    }


    if(frontDistance < 0)
    {
        // Không coi mất tín hiệu là vật cản đã biến mất.
        clearCounter = 0;
    }
}

void setup()
{
    Serial.begin(115200);

    delay(300);

    OLED_Init();

    OLED_Boot();

    delay(1000);

    INA219_Init();

    RGB_Init();

    RGB_Green();

    Buzzer_Init();

    UART_Init();

    Relay_Init();

    Touch_Init();

    ServoHCSR04_Init();

    Blynk_Init();

   MP3_Init();

    Beep();

    startupTimer = millis();

    Serial.println();
    Serial.println("==============================");
    Serial.println("ESP32 AGV READY");
    Serial.println("==============================");
}



void loop()
{
    unsigned long now = millis();


    Blynk_Update();



    static bool previousAgvStarted = false;

    Touch_Update();


if(agvStarted && !previousAgvStarted)
{
    agvState = RUN_LINE;

    goSent = false;

    obstacleTimer = 0;
    avoidTimer = 0;

    obstacleWarningSent = false;
    obstacleWasDetected = false;
    clearCounter = 0;

    Serial.println("[AGV] START LINE FOLLOW");

    UART_SendForce("<GO>");

    goSent = true;
}


    if(!agvStarted)
    {
        goSent = false;

        agvState = RUN_LINE;

        obstacleWarningSent = false;
        obstacleWasDetected = false;
        clearCounter = 0;
    }


    previousAgvStarted = agvStarted;


    bool scanEnabled =
        loadPower &&
        agvStarted &&
        !manualMode &&
        !sleepMode &&
        !blynkStopHold;

    ServoHCSR04_Enable(scanEnabled);

    if(scanEnabled)
    {
        Servo_Update();
    }


    if(now - inaTimer >= 500)
    {
        inaTimer = now;

        INA219_Update();
    }



    if(now - oledTimer >= 500)
    {
        oledTimer = now;

        OLED_Main(
            batteryVoltage,
            current_mA,
            batteryPercent
        );
    }


    if(!startupAudioDone &&
       now - startupTimer >= 3000)
    {
        startupAudioDone = true;

        MP3_Notify(MP3_START, 1);

        Serial.println("[MP3] STARTUP GREETING");
    }




   MP3_Update();


  

    if(UART_Available())
    {
        String msg = UART_Read();

        Serial.print("STM: ");

        Serial.println(msg);

        OLED_Message(msg);
    }



    if(now - printTimer >= 500)
    {
        printTimer = now;

        Serial.print("L=");
        Serial.print(leftDistance);

        Serial.print(" F=");
        Serial.print(frontDistance);

        Serial.print(" R=");
        Serial.println(rightDistance);
    }



    Obstacle_Update(now);


    if(!manualMode &&
       !sleepMode &&
       agvStarted &&
       !blynkStopHold &&
       loadPower)
    {
        switch(agvState)
        {

            case RUN_LINE:
            {
                if(
                    frontDistance != -1 &&
                    frontDistance < OBSTACLE_STOP_DISTANCE
                )
                {
                    UART_SendForce("<STOP>");

                    goSent = false;

                    obstacleTimer = now;

                    agvState = WAIT_OBSTACLE;

                    Serial.println("[AGV] OBSTACLE STOP");
                }
                else
                {
                    if(!goSent)
                    {
                        UART_SendForce("<GO>");

                        goSent = true;
                    }
                }

                break;
            }



            case WAIT_OBSTACLE:
            {
                if(
                    frontDistance == -1 ||
                    frontDistance >= OBSTACLE_STOP_DISTANCE
                )
                {
                    UART_SendForce("<GO>");

                    goSent = true;

                    agvState = RUN_LINE;

                    break;
                }


                if(now - obstacleTimer < 3000)
                {
                    break;
                }


                if(leftDistance > rightDistance)
                {
                    UART_SendForce("<TURN_LEFT>");
                }
                else
                {
                    UART_SendForce("<TURN_RIGHT>");
                }

                avoidTimer = now;

                agvState = AVOID;

                Serial.println("[AGV] AVOIDING");

                break;
            }

            case AVOID:
            {
                if(now - avoidTimer >= 1200)
                {
                    UART_SendForce("<GO>");

                    goSent = true;

                    agvState = RUN_LINE;

                    MP3_AvoidSuccess();

                    obstacleWarningSent = false;

                    Serial.println("[AGV] AVOID SUCCESS");
                }

                break;
            }
        }
    }


    if(now - rgbTimer >= 300)
    {
        rgbTimer = now;

        if(batteryPercent <= 20)
        {
            RGB_Red();
        }
        else if(sleepMode)
        {
            RGB_Blue();
        }
        else if(manualMode)
        {
            RGB_White();
        }
        else
        {
            RGB_Green();
        }
    }


    yield();
}