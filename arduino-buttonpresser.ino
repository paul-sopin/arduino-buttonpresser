#include <IRremote.hpp>
#include <Servo.h>
Servo myservo;
const int IR_RECEIVE_PIN = 11;
unsigned long lastButton = 0;

void setup() {
    Serial.begin(9600);
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
    myservo.attach(9);
    myservo.write(100);
}

void loop() {
    if (IrReceiver.decode()) {
        unsigned long code = IrReceiver.decodedIRData.decodedRawData;

        if (code != 0x0) {
            lastButton = code;
        }

        if (code == 0xBA45FF00) { // power button, jump normally servo
            myservo.write(130);
            delay(100);
            myservo.write(100);
        }
        else if (code == 0xB946FF00) { // volume up, hold down servo
            myservo.write(130);
            delay(100);
        }
        else if (code == 0xB847FF00) { // volume down, release servo
            myservo.write(100);
            delay(100);
        }
        else if (code == 0xBB44FF00 || (code == 0x0 && lastButton == 0xBB44FF00)) { // digital press
            Serial.println("PRESS");
        }
        else {
            Serial.println(code, HEX);
        }

        IrReceiver.resume();
    }
}