#ifndef UART_H
#define UART_H

#include <Arduino.h>

#include "config.h"

extern HardwareSerial STM_UART;


enum AGV_CMD
{
    CMD_GO,
    CMD_STOP,
    CMD_TURN_LEFT,
    CMD_TURN_RIGHT
};

void UART_Init();

void UART_Send(String cmd);

void UART_SendCommand(AGV_CMD cmd);

bool UART_Available();

void UART_SendForce(String cmd);

String UART_Read();

#endif