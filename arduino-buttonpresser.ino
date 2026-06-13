#include <IRremote.hpp>
#include <Servo.h>

Servo myservo;
const int IR_RECEIVE_PIN = 11; // Pin number for the IR receiver module

void setup() {
    Serial.begin(9600);
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); // Initialize the IR receiver
    myservo.attach(9);
    myservo.write(100);
}
            
void loop() {
    if (IrReceiver.decode()) {
        Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX); // Print the received IR data in hexadecimal format
        if (IrReceiver.decodedIRData.decodedRawData == 0xBA45FF00) { // (power button)
            myservo.write(130);
            delay(100);
            myservo.write(100);
        }
        else if (IrReceiver.decodedIRData.decodedRawData == 0xB946FF00) { // (volume up button)
            myservo.write(130);
            delay(100);
        }
        else if (IrReceiver.decodedIRData.decodedRawData == 0xB847FF00) { // (volume down button)
            myservo.write(100);
            delay(100);
        }
        IrReceiver.resume(); // Prepare to receive the next IR signal
    }
}