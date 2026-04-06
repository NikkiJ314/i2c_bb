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
    // digitalWrite(_SDA, HIGH);
    // digitalWrite(_SCL, HIGH);
}

void I2C_Wire::start() {
    //Start Condition
        //SDA transitions to LOW
        //SCL is HIGH
    
    //First ensure that both are HIGH
    writePin(_SDA, HIGH);
    writePin(_SCL, HIGH);

    delay(delay_time);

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

void I2C_Wire::writeByte(int byte) {
    //Suppose that the target byte was 0b11111111
    int i = 0;
    bool bits[8];

    //First ensure that SCL is LOW
    writePin(_SCL, LOW);

    for (int i = 0; i < 8; i++){
        bits[i] = 0x01 & (byte >> (7 - i));

        //Pull the data bit in the desired direction
        switch (bits[i]){
            case 0:
                writePin(_SDA, LOW);
            default:
                writePin(_SDA, HIGH);
        }

        //Pull the clock HIGH
        writePin(_SCL, HIGH);

        delay(delay_time);

        //Pull the clock LOW again
        writePin(_SCL, LOW);
        
        delay(delay_time);

        Serial.println(bits[i]);

    }

    //Transmitter releases SDA line
    pinMode(_SDA, INPUT);

    //HIGH clock cycle
    writePin(_SCL, HIGH);

    for (int i = 0; i < 100; i++){
        Serial.println(digitalRead(_SDA));
    }

    // int resp = digitalRead(_SDA);

    // if (resp == LOW) {
    //     Serial.println("HOLY SHIT!!");
    // }
    // if (resp = HIGH) {
    //     Serial.println("Sad");
    // }

    writePin(_SCL, LOW);

}

int I2C_Wire::writePin(int pin, int mode){

    //Open Drain; HIGH means to let pullups take care of it
    if (mode == HIGH) {
        pinMode(pin, INPUT);
        // digitalWrite(pin, HIGH);

        return 1;
    }

    //LOW
    if (mode == LOW) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);

        return 0;
    }

    return -1;

}