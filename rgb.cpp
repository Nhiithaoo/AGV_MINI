#include "rgb.h"

CRGB leds[NUM_LEDS];


void RGB_Init()
{
    FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);

    FastLED.clear();
    FastLED.show();
}


void RGB_Off()
{
    leds[0] = CRGB::Black;
    FastLED.show();
}


void RGB_Red()
{
    leds[0] = CRGB::Red;
    FastLED.show();
}

void RGB_Green()
{
    leds[0] = CRGB::Green;
    FastLED.show();
}


void RGB_Blue()
{
    leds[0] = CRGB::Blue;
    FastLED.show();
}


void RGB_Yellow()
{
    leds[0] = CRGB::Yellow;
    FastLED.show();
}

void RGB_White()
{
    leds[0] = CRGB::White;
    FastLED.show();
}