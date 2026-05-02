#include <Arduino.h>
#include "pins.h"
#include "i2c_bb.h"

int _SCL = ADC_SCL;
int _SDA = ADC_SDA;

void writePin(int pin, int mode){

    //Open Drain; HIGH means to let pullups take care of it
    if (mode == HIGH) {
        pinMode(pin, INPUT);
    }

    //LOW
    if (mode == LOW) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }

    delay(delay_time);
    pinMode(21, OUTPUT);
    digitalWrite(21, LOW);

}

void setup() {

    Serial.begin(115200);
    delay(100);

    I2C_Wire wire = I2C_Wire(25, 33);

    wire.start();

    if(wire.writeByte(0b10010000)) {
        for (;;) {
            Serial.println("NACK1");
            digitalWrite(21, HIGH);
        }
    }

    if(wire.writeByte(0b10001100)) {
        for (;;) {
            Serial.println("NACK2");
            digitalWrite(21, HIGH);
        }
    }

    wire.start();

    // if (wire.writeByte(0b10010001)) {
    //     for (;;) {
    //         Serial.println("NACK3");
    //         digitalWrite(21, HIGH);
    //     }
    // }

    //we should receive shtuff

}
 
void loop() {
    
}