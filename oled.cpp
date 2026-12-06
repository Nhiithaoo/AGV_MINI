#include "oled.h"

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);


void OLED_Init()
{
    Wire.begin(SDA_PIN, SCL_PIN);

    display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
    );

    display.clearDisplay();
    display.display();
}


void OLED_Boot()
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setTextColor(WHITE);

    display.setCursor(8, 8);
    display.println("AGV");

    display.setCursor(8, 35);
    display.println("START...");

    display.display();
}

void OLED_Main(
    float voltage,
    float current,
    int battery
)
{
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(WHITE);


    // Battery
    display.setCursor(0, 0);
    display.print("BAT:");
    display.print(battery);
    display.println("%");


    // Voltage
    display.setCursor(0, 15);
    display.print("U:");
    display.print(voltage, 3);
    display.println("V");


    // Current
    display.setCursor(0, 30);
    display.print("I:");
    display.print(current, 3);
    display.println("mA");


    display.display();
}


void OLED_Status(
    String mode,
    String stmAgv,
    String stmCharge
)
{
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(WHITE);


    display.setCursor(0, 0);
    display.print("MODE:");
    display.println(mode);


    display.setCursor(0, 18);
    display.print("AGV:");
    display.println(stmAgv);


    display.setCursor(0, 36);
    display.print("CHARGE:");
    display.println(stmCharge);


    display.display();
}


void OLED_Message(String text)
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setTextColor(WHITE);

    display.setCursor(0, 20);
    display.println(text);

    display.display();
}