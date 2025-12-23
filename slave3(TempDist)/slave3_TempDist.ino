#include <Wire.h>
const int temp_pin = A0;
const int dist_pin = 4;
float temp;
float dist;
void setup() {
  pinMode(temp_pin,INPUT);
  pinMode(dist_pin,INPUT);
  Wire.begin(11);
  Wire.onReceive(receiveEvent);
  Wire.onRequest(requestEvent);
  Serial.begin(9600);
}
char command;
void receiveEvent(int howMany){
  if (Wire.available()) { 
    command = Wire.read();
  }

}
void requestEvent(){
  if (command=='T'){
    temp=analogRead(temp_pin);
    float voltage=temp/1023.0 * 5.0 * 1000;//convert to millivolt voltage
    temp=(voltage-500)/10;//convert voltage to temp
    char tempStr[10];
    dtostrf(temp, 6, 2, tempStr);
    Serial.print("Temp is: ");
    Serial.println(tempStr);
    for (int i=0; i<10;i++){
      Wire.write(tempStr[i]);
    }
    Wire.write('\0');
  }
  else if (command=='D'){
    int duration, dist;
    pinMode(dist_pin, OUTPUT);
    digitalWrite(dist_pin, LOW);
    delayMicroseconds(2);
    digitalWrite(dist_pin, HIGH);
    delayMicroseconds(5);
    digitalWrite(dist_pin, LOW);
    pinMode(dist_pin, INPUT);
    duration = pulseIn(dist_pin, HIGH);
    dist = duration / 29 / 2; // Convert time to distance in cm
    char distStr[10];
    dtostrf(dist, 6, 2, distStr);
    Serial.print("Dist is: ");
    Serial.println(distStr);
    for (int i=0; i<10;i++){
      Wire.write(distStr[i]);
    }
    Wire.write('\0');
    //Serial.print("Sending Distance: ");
    //Serial.println(dist);
    Wire.write((byte)dist);
  }
}
void loop() {
  // put your main code here, to run repeatedly:

}
