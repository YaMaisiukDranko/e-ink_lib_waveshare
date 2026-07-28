#include "TricolorEPD.h"

TricolorEPD::TricolorEPD(int8_t cs, int8_t dc, int8_t rst, int8_t busy) 
    : Adafruit_GFX(TRICOLOR_EPD_WIDTH, TRICOLOR_EPD_HEIGHT), _cs(cs), _dc(dc), _rst(rst), _busy(busy) {
}

void TricolorEPD::begin() {
    pinMode(_cs, OUTPUT);
    pinMode(_dc, OUTPUT);
    pinMode(_rst, OUTPUT);
    pinMode(_busy, INPUT);
    digitalWrite(_cs, HIGH);
}

void TricolorEPD::drawPixel(int16_t x, int16_t y, uint16_t color) {
    // 1. Adapt coordinates according to current rotation setting
    int16_t t;
    switch (rotation) {
        case 1: // Landscape
            t = x; 
            x = TRICOLOR_EPD_WIDTH - 1 - y; 
            y = t; 
            break;
        case 2: // Inverted portrait
            x = TRICOLOR_EPD_WIDTH - 1 - x; 
            y = TRICOLOR_EPD_HEIGHT - 1 - y; 
            break;
        case 3: // Inverted landscape
            t = x; 
            x = y; 
            y = TRICOLOR_EPD_HEIGHT - 1 - t; 
            break;
    }

    // 2. Adjust physical X-axis orientation
    x = TRICOLOR_EPD_WIDTH - 1 - x; 
    
    // 3. Boundary check
    if (x < 0 || x >= TRICOLOR_EPD_WIDTH || y < 0 || y >= TRICOLOR_EPD_HEIGHT) return;
    
    // 4. Calculate byte offset and bit positions in framebuffers
    uint32_t idx = (x / 8) + y * (TRICOLOR_EPD_WIDTH / 8);
    uint8_t bit = 0x80 >> (x % 8);

    if (color == 0xFFFF) { // WHITE
        black_buf[idx] |= bit;
        red_buf[idx] |= bit;
    } else if (color == 0x0000) { // BLACK
        black_buf[idx] &= ~bit;
        red_buf[idx] |= bit;
    } else { // RED
        black_buf[idx] |= bit;
        red_buf[idx] &= ~bit;
    }
}

void TricolorEPD::clear(uint16_t color) {
    memset(black_buf, 0xFF, TRICOLOR_EPD_BUFFER_SIZE);
    memset(red_buf, 0xFF, TRICOLOR_EPD_BUFFER_SIZE);
}

void TricolorEPD::update() {
    initDisplay();

    sendCommand(0x4E); sendData(0x00);
    sendCommand(0x4F); sendData(0x00); sendData(0x00);

    sendCommand(0x24); 
    for(uint16_t i = 0; i < TRICOLOR_EPD_BUFFER_SIZE; i++) sendData(black_buf[i]);

    sendCommand(0x26); 
    for(uint16_t i = 0; i < TRICOLOR_EPD_BUFFER_SIZE; i++) sendData(~red_buf[i]);

    sendCommand(0x22); 
    sendData(0xF7); 
    sendCommand(0x20); 
    
    waitBusy();
    
    sendCommand(0x10); 
    sendData(0x01);
}

void TricolorEPD::sendCommand(uint8_t command) {
    digitalWrite(_dc, LOW);
    digitalWrite(_cs, LOW);
    SPI.transfer(command);
    digitalWrite(_cs, HIGH);
}

void TricolorEPD::sendData(uint8_t data) {
    digitalWrite(_dc, HIGH);
    digitalWrite(_cs, LOW);
    SPI.transfer(data);
    digitalWrite(_cs, HIGH);
}

void TricolorEPD::waitBusy() {
    while (digitalRead(_busy) == HIGH) {
        delay(10);
    }
}

void TricolorEPD::initDisplay() {
    digitalWrite(_rst, LOW);
    delay(20);
    digitalWrite(_rst, HIGH);
    delay(20);

    sendCommand(0x12); // Software reset
    waitBusy();

    sendCommand(0x01); // Driver output control
    sendData(0x27);
    sendData(0x01);
    sendData(0x01);

    sendCommand(0x11); // Data entry mode
    sendData(0x03);

    sendCommand(0x44); // RAM X-address range
    sendData(0x00);
    sendData(0x13);

    sendCommand(0x45); // RAM Y-address range
    sendData(0x00);
    sendData(0x00);
    sendData(0x27);
    sendData(0x01);

    sendCommand(0x3C); // Border waveform setup
    sendData(0x05); 

    sendCommand(0x18); // Temperature sensor activation
    sendData(0x80); 
}