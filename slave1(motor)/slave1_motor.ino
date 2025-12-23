#include <Wire.h>
const int input2 = 2;
const int input1 = 3;
const int enablePin = 5;
const int switchPin = 4;
const int potPin = A0;
int motorSpeed = 0;
bool usePotentiometer = false;
int lastDebounceTime = 0;
const unsigned long debounceDelay = 50;
bool lastSwitchState = HIGH;
bool switchState = HIGH;

void setup() {
    pinMode(input2, OUTPUT);
    pinMode(input1, OUTPUT);
    pinMode(enablePin, OUTPUT);
    pinMode(switchPin, INPUT_PULLUP);
    pinMode(potPin, INPUT);
    Wire.begin(9);
    Wire.onReceive(receiveEvent);
    Serial.begin(9600);
}

void receiveEvent(int howMany) {
    if (usePotentiometer) return;
    char command = Wire.read();
    if (command == 'S' && Wire.available()) {
        motorSpeed = Wire.read();
    } 
    else if (command == 'F') {
        digitalWrite(input1, HIGH);
        digitalWrite(input2, LOW);
    }
    else if (command == 'R') {
        digitalWrite(input1, LOW);
        digitalWrite(input2, HIGH);
    }
    else if (command == 'X') {
        digitalWrite(input1, LOW);
        digitalWrite(input2, LOW);
        motorSpeed = 0;
    }
}

void loop() {
    debounceSwitch();
    updateMotorControl();
}

void debounceSwitch() {
    bool reading = digitalRead(switchPin);
    if (reading != lastSwitchState) {
        lastDebounceTime = millis();
    }
    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (reading == LOW && switchState == HIGH) {
            usePotentiometer = !usePotentiometer;
            Serial.print("Mode: ");
            Serial.println(usePotentiometer ? "Potentiometer" : "I2C");
        }
        switchState = reading;
    }
    lastSwitchState = reading;
}

void updateMotorControl() {
    if (usePotentiometer) {
        int potValue = analogRead(potPin);

        if (potValue > 550) {  // Forward
            digitalWrite(input1, HIGH);
            digitalWrite(input2, LOW);
            motorSpeed = map(potValue, 551, 1023, 0, 255);
        } 
        else if (potValue < 470) {  // Reverse
            digitalWrite(input1, LOW);
            digitalWrite(input2, HIGH);
            motorSpeed = map(potValue, 0, 469, 255, 0);  // reverse speed
        } 
        else {  // Stop (dead zone)
            digitalWrite(input1, LOW);
            digitalWrite(input2, LOW);
            motorSpeed = 0;
        }

        analogWrite(enablePin, motorSpeed);
    }
}