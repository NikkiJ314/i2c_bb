#include <Arduino.h>
#include "i2c_bb.h"
#include "pins.h"

I2C_Wire::I2C_Wire(int SCL, int SDA)  {
    _SCL = SCL;
    _SDA = SDA;

    digitalWrite(_SDA, HIGH);
    digitalWrite(_SCL, HIGH);
}

int I2C_Wire::start() {
    //Start Condition
        //SDA transitions to LOW
        //SCL is HIGH
    
    digitalWrite(_SDA, LOW);

}

int I2C_Wire::stop() {
    //Stop Condition
        // SDA transitions to HIGH
        // SCL is HIGH
}