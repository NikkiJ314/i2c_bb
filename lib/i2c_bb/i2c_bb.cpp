#include <Arduino.h>
#include "i2c_bb.h"
#include "pins.h"

// As a note, due to open-drain configuration, 
// we should configure SDA and SCL as inputs to pull them high.

I2C_Wire::I2C_Wire(int SCL, int SDA)  {
    _SCL = SCL;
    _SDA = SDA;

    //High Impedance -> Pulled Up
    writePin(_SCL, HIGH);
    writePin(_SDA, HIGH);
}

void I2C_Wire::start() {
    //Start Condition
        //SDA transitions to LOW
        //SCL is HIGH
    
    //First ensure that both are HIGH
    writePin(_SDA, HIGH);
    writePin(_SCL, HIGH);

    //Write SDA to LOW
    writePin(_SDA, LOW);

}

void I2C_Wire::stop() {
    //Stop Condition
        // SDA transitions to HIGH
        // SCL is HIGH
    
    //First ensure that SDA is LOW, SCL is HIGH
    writePin(_SDA, LOW);
    writePin(_SCL, HIGH);

    delay(delay_time);

    //Write SDA to HIGH
    writePin(_SDA, HIGH);
}

int I2C_Wire::writeByte(int byte) {
    int i = 0;
    bool bits[8];

    //First ensure that SCL is LOW
    writePin(SCL, LOW);

    for (int i = 0; i < 8; i++){
        bits[i] = 0x01 & (byte >> (7 - i));

        //Pull the data bit in the desired direction
        switch (bits[i]){
            case 0:
                writePin(SDA, LOW);
            default:
                writePin(SDA, HIGH);
        }

        //Pull the clock HIGH
        writePin(SCL, HIGH);

        //Pull the clock LOW again
        writePin(SCL, LOW);

    }

    //Transmitter releases SDA line
    writePin(SDA, HIGH);

    // //HIGH clock cycle
    // writePin(SCL, HIGH);

    // int ack = digitalRead(SDA);

    // writePin(SCL, LOW);

    // return !ack;
    return 1;

}

void I2C_Wire::writePin(int pin, int mode){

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

}