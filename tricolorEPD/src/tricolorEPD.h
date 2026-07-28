#ifndef TRICOLOR_EPD_H
#define TRICOLOR_EPD_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>

#define TRICOLOR_EPD_WIDTH 160
#define TRICOLOR_EPD_HEIGHT 296
#define TRICOLOR_EPD_BUFFER_SIZE (TRICOLOR_EPD_WIDTH * TRICOLOR_EPD_HEIGHT / 8)

class TricolorEPD : public Adafruit_GFX {
public:
    // Constructor
    TricolorEPD(int8_t cs, int8_t dc, int8_t rst, int8_t busy);
    
    // Initialize control pins
    void begin();
    
    // Override Adafruit_GFX drawing method
    void drawPixel(int16_t x, int16_t y, uint16_t color) override;
    
    // Clear display buffer (defaults to white)
    void clear(uint16_t color = 0xFFFF);
    
    // Transmit buffer data to the display and refresh panel
    void update();

private:
    uint8_t black_buf[TRICOLOR_EPD_BUFFER_SIZE];
    uint8_t red_buf[TRICOLOR_EPD_BUFFER_SIZE];
    int8_t _cs, _dc, _rst, _busy;

    // Low-level hardware communication helpers
    void sendCommand(uint8_t command);
    void sendData(uint8_t data);
    void waitBusy();
    void initDisplay();
};

#endif // TRICOLOR_EPD_H