// 500 microsec=0 degrees and 2500 microsec=180 degrees
#include <Wire.h>
const int servoPin = 3;  // Servo signal pin
void setup() {
  	Serial.begin(9600);
    pinMode(servoPin, OUTPUT);
    Wire.begin(10);  // Slave address = 10
    Wire.onReceive(receiveEvent);
    moveServo(0);  // Initialize servo at 0 degrees
}
void receiveEvent(int howMany) {
    if (Wire.available()) {
      int degree = Wire.read();
      moveServo(degree);         
    }
}
void moveServo(int angle) {
    // Convert angle (0-180) to pulse width (500-2500 microseconds)
    int pulseWidth = map(angle, 0, 180, 500, 2500);

    // maintain 50Hz
    for (int i = 0; i < 50; i++) { // Generate PWM for ~1 second
        digitalWrite(servoPin, HIGH);
        delayMicroseconds(pulseWidth);
        digitalWrite(servoPin, LOW);
        delayMicroseconds(20000 - pulseWidth); // Maintain 20ms total period
    }

    Serial.print("Rotated to: ");
    Serial.println(angle);
}
void loop() {
  	delay(10);
}

