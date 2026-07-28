#include <Arduino.h>
#include <SPI.h>
#include <TricolorEPD.h>

#define EPD_PWR_PIN   0   
#define EPD_BUSY_PIN  2   
#define EPD_CS_PIN    18
#define EPD_DC_PIN    19
#define EPD_RST_PIN   20

TricolorEPD display(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN);

int count = 0;

void setup() {
    Serial.begin(115200);

    pinMode(EPD_PWR_PIN, OUTPUT);
    digitalWrite(EPD_PWR_PIN, HIGH);
    delay(200);

    SPI.begin(6, -1, 7, EPD_CS_PIN);
    display.begin();
    display.setRotation(1);
}

void loop() {
    Serial.print("Refreshing screen with iteration: ");
    Serial.println(count);

    display.clear();

    // Screen layout
    display.drawRoundRect(5, 5, display.width() - 10, display.height() - 10, 5, 0xF800);

    display.setTextSize(2);
    display.setTextColor(0x0000);
    display.setCursor(25, 30);
    display.print("Loop Counter:");

    display.setTextSize(6);
    display.setTextColor(0xF800);
    display.setCursor(120, 70);
    display.print(count);

    // Full screen refresh (takes ~12-15s for 3-color panel)
    display.update();

    count++;
    if (count > 99) {
        count = 0;
    }

    // Delay before starting the next update cycle
    delay(5000);
}