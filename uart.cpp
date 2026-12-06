#include "uart.h"

HardwareSerial STM_UART(2);

static String rxData = "";
static String lastSend = "";

void UART_Init()
{
    STM_UART.begin(
        UART_BAUD,
        SERIAL_8N1,
        STM_RX,
        STM_TX
    );
}

void UART_Send(String cmd)
{
    if (cmd == lastSend)
    {
        return;
    }

    lastSend = cmd;

    STM_UART.println(cmd);

    Serial.print("TX -> ");
    Serial.println(cmd);
}

void UART_SendForce(String cmd)
{
    lastSend = cmd;

    STM_UART.println(cmd);

    Serial.print("TX -> ");
    Serial.println(cmd);
}


bool UART_Available()
{
    while (STM_UART.available())
    {
        char c = STM_UART.read();

        if (c == '\r')
        {
            continue;
        }

        if (c == '\n')
        {
            return true;
        }

        rxData += c;
    }

    return false;
}

String UART_Read()
{
    String s = rxData;

    rxData = "";

    s.trim();

    Serial.print("RX <- ");
    Serial.println(s);

    return s;
}