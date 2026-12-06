
#include "mp3.h"
#include "config.h"

#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>



HardwareSerial mp3Serial(1);

DFRobotDFPlayerMini mp3;


static bool mp3Ready = false;

static bool playing = false;

static uint16_t currentFile = 0;

static uint16_t pendingFile = 0;

static uint8_t currentPriority = 0;

static uint8_t pendingPriority = 0;

static bool obstacleActive = false;



static unsigned long mp3Timer = 0;



static uint16_t scheduledFile = 0;

static uint8_t scheduledPriority = 0;

static unsigned long scheduledTime = 0;

static bool scheduleActive = false;



void MP3_Init()
{
    mp3Ready = false;

    playing = false;

    currentFile = 0;

    pendingFile = 0;

    currentPriority = 0;

    pendingPriority = 0;

    mp3Serial.begin(
        MP3_BAUD,
        SERIAL_8N1,
        MP3_RX_PIN,
        MP3_TX_PIN
    );

    delay(1500);

    Serial.println("[MP3] CONNECTING...");

    if(mp3.begin(mp3Serial, false, false))
    {
        mp3Ready = true;

        mp3.volume(MP3_VOLUME);

        delay(500);

        Serial.println("[MP3] READY");
    }
    else
    {
        mp3Ready = false;

        Serial.println("[MP3] ERROR");
    }
}


void MP3_Play(uint16_t file)
{
    if(!mp3Ready || file == 0)
        return;

    mp3.play(file);

    currentFile = file;

    playing = true;

    mp3Timer = millis();

    Serial.print("[MP3] PLAY: ");

    Serial.println(file);
}


void MP3_Stop()
{
    if(!mp3Ready)
        return;

    mp3.stop();

    playing = false;

    currentFile = 0;

    currentPriority = 0;

    Serial.println("[MP3] STOP");
}


void MP3_Pause()
{
    if(!mp3Ready)
        return;

    mp3.pause();

    Serial.println("[MP3] PAUSE");
}


void MP3_Start()
{
    if(!mp3Ready)
        return;

    mp3.start();

    playing = true;

    mp3Timer = millis();

    Serial.println("[MP3] START");
}



void MP3_SetVolume(uint8_t volume)
{
    if(volume > 30)
        volume = 30;

    if(!mp3Ready)
        return;

    mp3.volume(volume);
}



bool MP3_IsPlaying()
{
    return playing;
}


void MP3_Notify(uint16_t file, uint8_t priority)
{
    if(!mp3Ready || file == 0)
        return;

    // Dang phat thong bao uu tien cao hon
    if(playing && priority < currentPriority)
    {
        return;
    }

    // Thong bao moi co uu tien cao hon
    if(playing && priority > currentPriority)
    {
        MP3_Stop();
    }

    // Luu thong bao cho hang doi
    pendingFile = file;

    pendingPriority = priority;
}



void MP3_ObstacleWarning(float distance)
{
    if(obstacleActive)
        return;

    if(distance < 0 || distance > 50)
        return;

    obstacleActive = true;

    Serial.print("[MP3] OBSTACLE: ");

    Serial.print(distance);

    Serial.println(" cm");

    MP3_Notify(MP3_OBSTACLE, 10);
}



void MP3_AvoidSuccess()
{
    obstacleActive = false;

    MP3_Notify(MP3_AVOID_SUCCESS, 9);
}


void MP3_ObstacleClear()
{
    obstacleActive = false;

    MP3_Notify(MP3_OBSTACLE_CLEAR, 9);
}


void MP3_Schedule(
    uint16_t file,
    uint8_t priority,
    uint32_t delayMs
)
{
    if(file == 0)
        return;

    scheduledFile = file;

    scheduledPriority = priority;

    scheduledTime = millis() + delayMs;

    scheduleActive = true;
}


void MP3_Update()
{
    if(!mp3Ready)
        return;

    unsigned long now = millis();


    if(scheduleActive &&
       (long)(now - scheduledTime) >= 0)
    {
        scheduleActive = false;

        MP3_Notify(
            scheduledFile,
            scheduledPriority
        );
    }


    if(mp3.available())
    {
        uint8_t type = mp3.readType();

        int value = mp3.read();

        switch(type)
        {
            case DFPlayerPlayFinished:

                Serial.print("[MP3] FINISHED: ");

                Serial.println(value);

                playing = false;

                currentFile = 0;

                currentPriority = 0;

                break;


            case DFPlayerError:

                Serial.print("[MP3] ERROR: ");

                Serial.println(value);

                break;


            case DFPlayerCardInserted:

                Serial.println("[MP3] CARD INSERTED");

                break;


            case DFPlayerCardRemoved:

                Serial.println("[MP3] CARD REMOVED");

                break;


            case DFPlayerCardOnline:

                Serial.println("[MP3] CARD ONLINE");

                break;


            default:

                break;
        }
    }


    if(!playing && pendingFile != 0)
    {
        uint16_t file = pendingFile;

        uint8_t priority = pendingPriority;

        pendingFile = 0;

        pendingPriority = 0;

        currentPriority = priority;

        MP3_Play(file);
    }
}