
#ifndef MP3_H
#define MP3_H

#include <Arduino.h>


void MP3_Init();


void MP3_Play(uint16_t file);
void MP3_Stop();
void MP3_Pause();
void MP3_Start();

void MP3_SetVolume(uint8_t volume);

bool MP3_IsPlaying();


void MP3_Notify(uint16_t file, uint8_t priority);


void MP3_ObstacleWarning(float distance);

void MP3_AvoidSuccess();

void MP3_ObstacleClear();


void MP3_Update();


void MP3_Schedule(
    uint16_t file,
    uint8_t priority,
    uint32_t delayMs
);

#endif