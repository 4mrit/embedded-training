#include <Arduino.h>
#include <Servo.h>

Servo lidServo;

void setup() {
  Serial.begin(9600);
  lidServo.attach(9,500,2500);
}

void loop() {
  // for (int i = 0; i < 180; i++) {
    lidServo.write(0);
    Serial.print(0);
    Serial.println(" deg");
  // }
    delay(2000);
  // for (int i = 180; i < 0; i--){
    lidServo.write(180);
    Serial.print(180);
    Serial.println(" deg");
  //   delay(10);
  // }
  //
    delay(2000);
}

// #include "pins_arduino.h"
// #include <Arduino.h>
// #include <Servo.h>
//
// unsigned long int lastLidOpenedTime; 
//
// const int SERVO_MOTOR_SIGNAL_PIN = 11; //pwm pin  2,4, 12-19, 21-23 , 25-27 , 32,33
// const int LID_START_POSITION = 0;
// const int LID_ENDING_POSITION = 180;
// const int LID_OPENING_TIME_IN_MS = 3000;
// const int GARBAGE_LEVEL_TRIGGER_PIN = 2;
// const int GARBAGE_LEVEL_ECHO_PIN = 5;
// const int OBJECT_DISTANCE_TRIGGER_PIN = 19;
// const int OBJECT_DISTANCE_ECHO_PIN = 21;
// const int MIN_DISTANCE_TO_OPEN_LID = 10;
//
// Servo lidServo;
// bool isLidOpen;
//
// void rotateMotor(int,int);
// void openLid();
// void closeLid();
// void setData();
// bool personIsNear();
// int calculateSonarDistance(int, int);
// int getGarbageLevel();
// int getObjectDistance();
//
// // Servo myservo;
//
// void setup() {
//   Serial.begin(9600);
//   lidServo.attach(SERVO_MOTOR_SIGNAL_PIN);
//   //
//   pinMode(LED_BUILTIN,OUTPUT);
//   //
//   // pinMode(GARBAGE_LEVEL_TRIGGER_PIN, OUTPUT);
//   // pinMode(GARBAGE_LEVEL_ECHO_PIN, INPUT);
//
//   // pinMode(OBJECT_DISTANCE_TRIGGER_PIN , OUTPUT);
//   // pinMode(OBJECT_DISTANCE_ECHO_PIN ,INPUT);
// }
//
// int delayTime = 5000;
// void loop() {
//   // if(personIsNear()){
//     // openLid();
//   // }else{
//     // closeLid();
//   // }
//   //
//     lidServo.write(0);
//     Serial.println("Rotating motor to : 0 degrees ");
//     delay(3000);       // Wait for the rest of the 20ms frame
//     lidServo.write(180);
//     Serial.println("Rotating motor to : 180 degrees ");
//     delay(3000);       // Wait for the rest of the 20ms frame
//
// }
//
// void openLid(){
//    if(isLidOpen == true )
//     return;
//
//   if(lastLidOpenedTime + LID_OPENING_TIME_IN_MS > millis())
//     return;
//
//   Serial.println("Opening Lid !!");
//   rotateMotor(LID_ENDING_POSITION,LID_START_POSITION);
//   lastLidOpenedTime = millis();
//   isLidOpen = true;
// }
//
// void closeLid(){
//   if(isLidOpen == false)
//     return;
//
//   Serial.println("Closing Lid !!");
//   rotateMotor(LID_START_POSITION,LID_ENDING_POSITION);
//   isLidOpen = false;
// }
//
// void rotateMotor(int startingPosition , int endingPosition){
//   // Serial.printf("Roatting motor from %d degrees to %d degrees !!\n", startingPosition,endingPosition);
//   for (int pos = startingPosition; pos <= endingPosition; startingPosition < endingPosition ? pos++ : pos--) { // goes from 0 degrees to 180 degrees
//     lidServo.write(pos);              // tell servo to go to position in variable 'pos'
//     delay(15);                       // waits 15 ms for the servo to reach the position
//   }
//   lidServo.write(endingPosition);
// }
//
// int calculateSonarDistance(int triggerPin , int echoPin){
//   digitalWrite(triggerPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(triggerPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(triggerPin, LOW);
//
//   long duration = pulseIn(echoPin, HIGH);
//   int distance = duration *0.034 / 2;
//
//   return distance;
// }
//
// int getGarbageLevel(){
//   int level = calculateSonarDistance(GARBAGE_LEVEL_TRIGGER_PIN, GARBAGE_LEVEL_ECHO_PIN);
//   // Serial.printf("Garbage Level :  %d \n", level);
//   return level;
// }
//
// int getObjectDistance(){
//   int distance = calculateSonarDistance(OBJECT_DISTANCE_TRIGGER_PIN , OBJECT_DISTANCE_ECHO_PIN);
//   return distance;
// }
//
//
// bool personIsNear(){
//   int total = 0;
//   for(int i = 0; i < 10; i++){
//     total += getObjectDistance();
//   } 
//   int avg = total / 10;
//   Serial.print("Avg Distance : ");
//   Serial.println(avg);
//   if(avg < 15 )
//   {
//     return true;
//   }
//   return false;
// }
//
