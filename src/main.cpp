#include <Arduino.h>
#include "pins.h"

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
    //First ensure that both are HIGH
    writePin(SDA, HIGH);
    writePin(SCL, HIGH);

    

    //Write SDA to LOW
    writePin(SDA, LOW);

    


    int i = 0;
    bool bits[8] = {1, 0, 0, 1, 0, 0, 0, 0};

    //First ensure that SCL is LOW
    writePin(SCL, LOW);

    for (int i = 0; i < 8; i++){
        // bits[i] = 0x01 & (byte >> (7 - i));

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
        
        // Serial.println(bits[i]);
        

    }

    //Transmitter releases SDA line
    writePin(SDA, HIGH);

    //HIGH clock cycle
    writePin(SCL, HIGH);
    // delay(1);

    // for (int i = 0; i < 100; i++){
    //     Serial.println(digitalRead(SDA));
    // }

    Serial.print(count);
    Serial.print(" ");

    int resp = digitalRead(SDA);

    if (resp == LOW) {
        Serial.println("HOLY SHIT!!");
    }
    if (resp == HIGH) {
        Serial.println("Sad");
    }

    writePin(SCL, LOW);

    count++;

    for (;;) {
        
    }
}