#include <Arduino.h>

static const int spiClk = 1000000;  // 1 MHz

uint8_t segmentMap[] = {
    0x76, // H
    0x79, // E
    0x38, // L
    0x38, // L
    0x3F  // O
};

// (S)DIO
#define DATA 19
// CLK
#define CLOCK 23
// STB
#define CHIP_SELECT 5

void start() {
    digitalWrite(CHIP_SELECT, LOW);
}

void stop() {
    digitalWrite(CHIP_SELECT, HIGH);
}

void writeByte(uint8_t data) {
    pinMode(DATA, OUTPUT);

    for (int i = 0; i < 8; i++) {
        digitalWrite(CLOCK, LOW);

        pinMode(DATA, OUTPUT);
        digitalWrite(DATA, (data >> i) & 0x01);

        digitalWrite(CLOCK, HIGH);
    }

    // ACK bit (ignored)
    digitalWrite(CLOCK, LOW);
    pinMode(DATA, INPUT_PULLUP);
    digitalWrite(CLOCK, HIGH);
}

void sendCommand(uint8_t cmd) {
    start();
    writeByte(cmd);
    stop();
}

uint8_t readByte() {
    uint8_t data = 0;

    pinMode(DATA, INPUT_PULLUP);  // release line so TM1723 can drive it

    for (int i = 0; i < 8; i++) {
        digitalWrite(CLOCK, LOW);
        delayMicroseconds(2);

        digitalWrite(CLOCK, HIGH);

        if (digitalRead(DATA)) {
            data |= (1 << i);
        }

        delayMicroseconds(2);
    }

    return data;
}

uint32_t readButtons() {
    uint32_t keys = 0;

    start();
    writeByte(0x42);   // 🔥 command: read key scan data

    pinMode(DATA, INPUT_PULLUP);  // IMPORTANT: switch to input

    for (int i = 0; i < 4; i++) {
        uint8_t b = readByte();
        keys |= (b << (i * 8));
    }

    stop();

    return keys;
}

void initDisplay() {
    sendCommand(0x40); // auto-increment mode
    sendCommand(0x80); // display ON, max brightness
}

void displayHello() {
    start();
    writeByte(0xC0); // address command

    for (const unsigned char i : segmentMap) {
        writeByte(i);
    }

    stop();
}

void setup() {
    // put your setup code here, to run once:
    Serial.begin(115200);


    // pinMode(CHIP_SELECT, OUTPUT);
    // pinMode(CLOCK, OUTPUT);
    // pinMode(DATA, OUTPUT);

    // digitalWrite(CHIP_SELECT, HIGH);

    // initDisplay();
    // displayHello();
}

void loop() {
    /*uint32_t buttons = readButtons();

    if (buttons != 0) {
        Serial.print("Buttons: ");
        Serial.println(buttons, BIN);
    }

    if (buttons & 0x01) {
        Serial.println("Button 1");
    }

    if (buttons & 0x02) {
        Serial.println("Button 2");
    }

    delay(200);*/
}