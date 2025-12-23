#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SLAVE_ADDR1 9   // Motor Arduino
#define SLAVE_ADDR2 10  // Servo Arduino
#define SLAVE_ADDR3 11  // Sensor Arduino

#define TEMP_ANS 5
#define DIST_ANS 5 

LiquidCrystal_I2C lcd(32, 16, 2);

const int switchPin = 3; 
bool motorSelected = false; 

bool liveTemp = false;  
bool liveDist = false;

void setup() {
    pinMode(switchPin, INPUT_PULLUP);
    Serial.begin(9600);  
    Wire.begin();   
    lcd.begin(16, 2);
    lcd.backlight();

    Serial.println("Master Ready.");
    Serial.println("FOR SLAVE1(DC MOTOR): SPEED:150, FORWARD, REVERSE, STOP");
    Serial.println("FOR SLAVE2(Servo motor): DEGREE:90");
    Serial.println("FOR SLAVE3(sensors): LIVE TEMP, LIVE DIST, LIVE BOTH, STOP SENSORS");
}
void loop() {
    bool previousState = motorSelected;  
    motorSelected = digitalRead(switchPin) == LOW; // LOW = Motor, HIGH = Servo

    if (motorSelected != previousState) { // Only update if the state has changed
        if (motorSelected) {
            Wire.beginTransmission(SLAVE_ADDR1);
            Wire.write('M'); 
            Wire.endTransmission();
            Serial.println("Mode: Motor Control");
        } else {
            Wire.beginTransmission(SLAVE_ADDR2);
            Wire.write('S'); 
            Wire.endTransmission();
            Serial.println("Mode: Servo Control");
        }
    }
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim(); 
        if (motorSelected) {
            handleMotorCommand(command);
        } 
      	else {
            handleServoCommand(command);
        }
        handleSensorCommand(command);
    }
    if (liveTemp) {
        requestSensorData('T', "Temp: ", "C  ");
    }
    if (liveDist) {
        requestSensorData('D', "Dist: ", "cm ");
    }
    delay(500);
}
void handleMotorCommand(String command) {
    if (command.startsWith("SPEED:")) { 
        int speed = command.substring(6).toInt(); 
        speed = constrain(speed, 0, 255); 
        Wire.beginTransmission(SLAVE_ADDR1);
        Wire.write('S');  
        Wire.write(speed);
        Wire.endTransmission();
        Serial.println("Sent to Motor: " + command);
      	lcd.setCursor(0, 0);
        lcd.print("SPEED: ");
        lcd.print(speed);
        lcd.print("       ");
    }
    else if (command == "FORWARD") {
        Wire.beginTransmission(SLAVE_ADDR1);
        Wire.write('F');
        Wire.endTransmission();
        Serial.println("Sent to Motor: FORWARD");
    }
    else if (command == "REVERSE") {
        Wire.beginTransmission(SLAVE_ADDR1);
        Wire.write('R');
        Wire.endTransmission();
        Serial.println("Sent to Motor: REVERSE");
    }
    else if (command == "STOP") {
        Wire.beginTransmission(SLAVE_ADDR1);
        Wire.write('X');
        Wire.endTransmission();
        Serial.println("Sent to Motor: STOP");
    }
}

void handleServoCommand(String command) {
    if (command.startsWith("DEGREE:")) {
        int angle = command.substring(7).toInt();
        Wire.beginTransmission(SLAVE_ADDR2);
        Wire.write(angle);
        Wire.endTransmission();
        Serial.println("Sent to Servo: " + command);
        lcd.setCursor(0, 1);
        lcd.print("Angle: ");
        lcd.print(angle);
        lcd.print("       ");
    }
}

void handleSensorCommand(String command) {
    if (command == "LIVE TEMP") {
        liveTemp = true;
        Serial.println("Live Temperature ON");
    }
    else if (command == "LIVE DIST") {
        liveDist = true;
        Serial.println("Live Distance ON");
    }
    else if (command == "LIVE BOTH") {
        liveTemp = true;
        liveDist = true;
        Serial.println("Live Temperature and Distance ON");
    }
    else if (command == "STOP SENSORS") {
        liveTemp = false;
        liveDist = false;
        Serial.println("Live Sensor Data OFF");
        lcd.clear();
    }
}

void requestSensorData(char sensorType, String prefix, String suffix) {
    Wire.beginTransmission(SLAVE_ADDR3);
    Wire.write(sensorType);
    Wire.endTransmission();
    delay(50);
    Wire.requestFrom(SLAVE_ADDR3, TEMP_ANS);

    String data = "";
    while (Wire.available()) {
        char b = Wire.read();
        data += b;
    }
    if (sensorType == 'T') {
        lcd.setCursor(0, 0);
    } else if (sensorType == 'D') {
        lcd.setCursor(0, 1);
    }
    lcd.print(prefix);
    lcd.print(data);
    lcd.print(suffix);
}
