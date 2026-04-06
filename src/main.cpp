#include <Arduino.h>
#include "i2c_bb.h"
#include "pins.h"

void setup() {
    Serial.begin(115200);
    delay(10);

    I2C_Wire wire = I2C_Wire(ADC_SDA, ADC_SCL);

    wire.start();
    wire.writeByte(0b10010000);

    delay(100);
}

void loop() {
    
}

