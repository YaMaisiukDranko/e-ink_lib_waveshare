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
    display.setRotation(1);

    display.clear();

    // Outer frames
    display.drawRect(0, 0, display.width(), display.height(), 0x0000);
    display.drawRect(2, 2, display.width() - 4, display.height() - 4, 0xF800);

    // Shapes showcase
    display.fillRect(15, 20, 50, 40, 0x0000);        // Black filled rectangle
    display.fillRoundRect(80, 20, 50, 40, 8, 0xF800); // Red rounded rectangle

    display.drawCircle(40, 100, 20, 0xF800);          // Red circle outline
    display.fillCircle(105, 100, 20, 0x0000);         // Black filled circle

    display.drawLine(150, 20, 280, 120, 0xF800);      // Red diagonal line
    display.drawTriangle(170, 110, 200, 60, 230, 110, 0x0000); // Black triangle

    display.update();
}

void loop() {}