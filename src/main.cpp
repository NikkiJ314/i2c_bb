#include <Arduino.h>
#include "/Users/Nik/hi/hello/lib/i2c_bb.h"

void setup() {
    Serial.begin(115200);

    delay(100);
}

void loop () {
    Serial.println("Hello!");
}

