#ifndef CONFIG_H
#define CONFIG_H

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

// I2C
#define SDA_PIN 21
#define SCL_PIN 22

// RGB
#define LED_PIN 2
#define NUM_LEDS 1

// Buzzer
#define BUZZER_PIN 4

// Servo
#define SERVO_PIN 19

// HC-SR04
#define TRIG_PIN 23
#define ECHO_PIN 18

// UART STM32
#define STM_RX 16
#define STM_TX 17
#define UART_BAUD   115200

//Blynk
#define BLYNK_TEMPLATE_ID "TMPL6I_Mp5Tfy"
#define BLYNK_TEMPLATE_NAME "AGV"
#define BLYNK_AUTH_TOKEN "nMEkVEAO2sUszYdH8VbOEnI94V9nM4Vy"

//relay
//#define RELAY_PIN 26


// DFPLAYER MINI 
#define MP3_RX_PIN      33
#define MP3_TX_PIN      25
#define MP3_BAUD        9600
#define MP3_VOLUME      23


#define MP3_START          1
#define MP3_BATTERY        2

#define MP3_AUTO           3
#define MP3_MANUAL         4
#define MP3_PAUSE          5
#define MP3_STOP           6

#define MP3_SLOW_JOY       7
#define MP3_SLOW_LINE      8

#define MP3_OBSTACLE       9
#define MP3_AVOID_SUCCESS  10
#define MP3_OBSTACLE_CLEAR 11

#define MP3_CONNECTED      12

/* 10	Cảnh báo vật cản
9	Đã né / vật cản đã di chuyển
8	STOP
7	Tạm dừng
6	AUTO / Joystick
5	Slow
1	Chào và thông báo pin*/
//touch

#define TOUCH_PIN 27

#endif