#include "config.h"
#include "agv_blynk.h"
#include "uart.h"
#include "rgb.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <math.h>
#include "mp3.h"
#include "touch.h"

extern bool goSent;
static bool lastSlowMode = false;
static bool lastLineFastMode = false;
static bool lastManualMode = false;
static bool lastStopHold = false;

char ssid[] = "22.10_304";
char pass[] = "68686868";
bool manualMode = false;
bool slowMode = false;

bool lineFastMode = false;
bool blynkStopHold = false;

int joyX = 0;
int joyY = 0;


BLYNK_CONNECTED()
{
    Serial.println();
    Serial.println("================================");
    Serial.println("       BLYNK CONNECTED");
    Serial.println("================================");
}

BLYNK_WRITE(V15)
{
    bool newMode = param.asInt();

    if(lineFastMode == newMode)
        return;

    lineFastMode = newMode;

    if(lineFastMode)
    {
        Serial.println("[AGV] AUTO FAST");

        if(agvStarted && !manualMode && !sleepMode)
        {
            UART_SendForce("<AUTO_FAST>");
        }
    }
    else
    {
        Serial.println("[AGV] AUTO SLOW");

        if(agvStarted && !manualMode && !sleepMode)
        {
            UART_SendForce("<AUTO_SLOW>");

            MP3_Schedule(MP3_SLOW_LINE, 5, 1000);
        }
    }

    lastLineFastMode = lineFastMode;
}


BLYNK_WRITE(V11)
{
    joyX = param.asInt();

    if(joyX > 255)
        joyX = 255;

    if(joyX < -255)
        joyX = -255;
}


BLYNK_WRITE(V12)
{
    joyY = param.asInt();

    if(joyY > 255)
        joyY = 255;

    if(joyY < -255)
        joyY = -255;
}


BLYNK_WRITE(V3)
{
    if(param.asInt())
    {
        if(manualMode)
        {
            manualMode = false;

            joyX = 0;
            joyY = 0;

            UART_SendForce("<STOP>");

            goSent = false;
        }

        RGB_Green();

        Serial.println("[AGV] AUTO MODE");

        if(agvStarted && !sleepMode)
        {
            MP3_Schedule(MP3_AUTO, 6, 1000);
        }
    }
}


BLYNK_WRITE(V8)
{
    if(param.asInt())
    {
        if(blynkStopHold)
            return;

        manualMode = false;

        joyX = 0;
        joyY = 0;

        blynkStopHold = true;

        UART_SendForce("<STOP>");

        goSent = false;

        MP3_Schedule(MP3_STOP, 8, 1000);

        Serial.println("[AGV] STOP HOLD");
    }
}

BLYNK_WRITE(V13)
{
    if(param.asInt())
    {
        if(manualMode)
            return;

        manualMode = true;

        joyX = 0;
        joyY = 0;

        UART_SendForce("<MANUAL,0,0>");

        RGB_White();

        Serial.println("[AGV] MANUAL MODE");

        if(agvStarted && !sleepMode)
        {
            MP3_Schedule(MP3_MANUAL, 6, 1000);
        }
    }
    else
    {
        if(!manualMode)
            return;

        manualMode = false;

        joyX = 0;
        joyY = 0;

        UART_SendForce("<STOP>");

        goSent = false;

        RGB_Green();

        Serial.println("[AGV] RETURN AUTO");

        if(agvStarted && !sleepMode)
        {
            MP3_Schedule(MP3_AUTO, 6, 1000);
        }
    }
}

// SLOW MODE
// V14
//
// V14 = 0 -> NHANH
// V14 = 1 -> CHẬM

BLYNK_WRITE(V14)
{
    bool newSlowMode = param.asInt();

    if(slowMode == newSlowMode)
        return;

    slowMode = newSlowMode;

    joyX = 0;
    joyY = 0;

    if(slowMode)
    {
        Serial.println("[AGV] SLOW MODE ON");

        if(manualMode && agvStarted)
        {
            MP3_Schedule(MP3_SLOW_JOY, 5, 1000);
        }
    }
    else
    {
        Serial.println("[AGV] SLOW MODE OFF");
    }

    if(manualMode)
    {
        UART_SendForce("<MANUAL,0,0>");
    }
}



void Blynk_Init()
{
    WiFi.mode(WIFI_STA);

    WiFi.begin(ssid, pass);

    Serial.print("Connecting WiFi");

    while(WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(300);
    }

    Serial.println();
    Serial.println("WiFi Connected");

    Serial.print("IP: ");
    Serial.println(WiFi.localIP());



    Blynk.config(BLYNK_AUTH_TOKEN);

    Blynk.connect(3000);


    if(Blynk.connected())
    {
        Serial.println("Blynk Connected");
    }
    else
    {
        Serial.println("Blynk connection failed");
    }
}


void Blynk_Update()
{
    static unsigned long reconnectTimer = 0;



    if(WiFi.status() != WL_CONNECTED)
    {
        if(millis() - reconnectTimer > 5000)
        {
            reconnectTimer = millis();

            Serial.println("[WiFi] Reconnecting...");

            WiFi.disconnect();
            WiFi.begin(ssid, pass);
        }

        return;
    }

    if(!Blynk.connected())
    {
        if(millis() - reconnectTimer > 3000)
        {
            reconnectTimer = millis();

            Serial.println("[Blynk] Reconnecting...");

            Blynk.connect(1000);
        }

        return;
    }


    Blynk.run();



    static unsigned long joyTimer = 0;

if(!manualMode || !agvStarted || sleepMode || blynkStopHold)
{
    return;
}



    if(millis() - joyTimer < 30)
        return;

    joyTimer = millis();


    float x = joyX / 255.0f;
    float y = joyY / 255.0f;


    if(fabs(x) < 0.05f)
        x = 0;

    if(fabs(y) < 0.05f)
        y = 0;


    x = 0.35f * x + 0.65f * x * x * x;
    y = 0.35f * y + 0.65f * y * y * y;


    float steer = x;

    steer *= 1.0f - 0.45f * fabs(y);


    float left = y + steer;
    float right = y - steer;



    float m = fmax(fabs(left), fabs(right));

    if(m > 1.0f)
    {
        left /= m;
        right /= m;
    }



    float maxPWM;


    if(slowMode)
    {

        maxPWM = 100.0f;
    }
    else
    {

        maxPWM = 255.0f;
    }


    // Làm tốc độ tăng/giảm từ từ.
    // Tránh xe giật khi joystick thay đổi.


    static float outL = 0;
    static float outR = 0;


    float targetL = left * maxPWM;
    float targetR = right * maxPWM;


    float accel = 0.18f;
    float brake = 0.10f;



    if(fabs(targetL) > fabs(outL))
    {
        outL += (targetL - outL) * accel;
    }
    else
    {
        outL += (targetL - outL) * brake;
    }



    if(fabs(targetR) > fabs(outR))
    {
        outR += (targetR - outR) * accel;
    }
    else
    {
        outR += (targetR - outR) * brake;
    }



    if(outL > maxPWM)
        outL = maxPWM;

    if(outL < -maxPWM)
        outL = -maxPWM;


    if(outR > maxPWM)
        outR = maxPWM;

    if(outR < -maxPWM)
        outR = -maxPWM;



    int L = (int)outL;
    int R = (int)outR;


    if(L != 0 && abs(L) < 55)
    {
        L = L > 0 ? 55 : -55;
    }


    if(R != 0 && abs(R) < 55)
    {
        R = R > 0 ? 55 : -55;
    }



    if(slowMode)
    {
        if(L > 100)
            L = 100;

        if(L < -100)
            L = -100;

        if(R > 100)
            R = 100;

        if(R < -100)
            R = -100;
    }
    else
    {
        if(L > 255)
            L = 255;

        if(L < -255)
            L = -255;

        if(R > 255)
            R = 255;

        if(R < -255)
            R = -255;
    }



    String cmd =
        "<MANUAL," +
        String(L) +
        "," +
        String(R) +
        ">";


    UART_SendForce(cmd);
}


void Blynk_SendValue(int pin, float value)
{
    if(Blynk.connected())
    {
        Blynk.virtualWrite(pin, value);
    }
}