#include <Arduino.h>
#include "pins.h"
#include "i2c_bb.h"

void writePin(int pin, int mode){

    //Open Drain; HIGH means to let pullups take care of it
    if (mode == HIGH) {
        pinMode(pin, INPUT);
        // digitalWrite(pin, HIGH);

        
    }

    //LOW
    if (mode == LOW) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);

        
    }

    delay(delay_time);

}

int count = 0;

void setup() {

    Serial.begin(115200);
    delay(100);


}
 
void loop() {
    // //First ensure that both are HIGH
    // writePin(SDA, HIGH);
    // writePin(SCL, HIGH);

    

    // //Write SDA to LOW
    // writePin(SDA, LOW);
    I2C_Wire wire = I2C_Wire(ADC_SCL, ADC_SDA);
    wire.start();
    int ack = wire.writeByte(0b10010000);

    if (ack) {
        Serial.println("nut");
    }

    for (;;) {

    }
}