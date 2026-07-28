#include <Arduino.h>
#include <SPI.h>
#include <TricolorEPD.h>

#define EPD_PWR_PIN   0   
#define EPD_BUSY_PIN  2   
#define EPD_CS_PIN    18
#define EPD_DC_PIN    19
#define EPD_RST_PIN   20

TricolorEPD display(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN);

void setup() {
    Serial.begin(115200);

    pinMode(EPD_PWR_PIN, OUTPUT);
    digitalWrite(EPD_PWR_PIN, HIGH);
    delay(200);

    SPI.begin(6, -1, 7, EPD_CS_PIN);
    display.begin();
    display.setRotation(1); // Landscape mode

    display.clear();

    // Title in Black
    display.setTextSize(2);
    display.setTextColor(0x0000); 
    display.setCursor(10, 15);
    display.print("TricolorEPD Library");

    // Subtitle in Red
    display.setTextSize(1);
    display.setTextColor(0xF800); 
    display.setCursor(10, 45);
    display.print("SSD1680 Tri-Color E-Paper Display");

    // Small body text
    display.setTextColor(0x0000);
    display.setCursor(10, 70);
    display.print("Supports Adafruit_GFX drawing API.");
    
    display.setCursor(10, 85);
    display.setTextColor(0xF800);
    display.print("Red, Black, and White pixel rendering.");

    display.update();
}

void loop() {}