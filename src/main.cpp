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

}

void setup() {

    Serial.begin(115200);
    delay(100);

    pinMode(_SDA, INPUT);
    pinMode(_SCL, INPUT);

    writePin(_SCL, HIGH);
    writePin(_SDA, HIGH);

}
 
void loop() {
    int SCL = _SCL;
    int SDA = _SDA;

    /* START CONDITION */
    //First ensure that both are HIGH
    writePin(_SDA, HIGH);
    writePin(_SCL, HIGH);

    //Write SDA to LOW
    writePin(_SDA, LOW);

    int i = 0;
    bool bits[8];
    int byte = 0b10010000;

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

    
    Serial.println("Before Releasing SDA");
    for (i = 0; i < 100; i++) {
        Serial.print("1 #");
        Serial.print(i);
        Serial.print(" ---: ");
        Serial.println(digitalRead(SDA));
    }

    //Transmitter releases SDA line
    writePin(SDA, HIGH);

    Serial.println("After Releasing SDA, before pulling CLK HIGH");
    for (i = 0; i < 100; i++) {
        Serial.print("2 #");
        Serial.print(i);
        Serial.print(" ---: ");
        Serial.println(digitalRead(SDA));
    }

    //HIGH clock cycle
    writePin(SCL, HIGH);

    Serial.println("After pulling CLK HIGH");
    for (i = 0; i < 100; i++) {
        Serial.print("3 #");
        Serial.print(i);
        Serial.print(" ---: ");
        Serial.println(digitalRead(SDA));
    }


    int ack = digitalRead(SDA);

    writePin(SCL, LOW);

    Serial.println("After pulling CLK LOW");
    for (i = 0; i < 100; i++) {
        Serial.print("4 #");
        Serial.print(i);
        Serial.print(" ---: ");
        Serial.println(digitalRead(SDA));
    }

    for (;;) {

    }
    
}