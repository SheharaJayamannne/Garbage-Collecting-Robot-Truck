#include <Servo.h>

Servo base;      
Servo shoulder;  
Servo elbow;     
Servo gripper;   
Servo door;      

void setup() {
    Serial.begin(9600);
    base.attach(3);
    shoulder.attach(11);
    elbow.attach(12);
    gripper.attach(13);
    door.attach(2);  

    base.write(180);  
    shoulder.write(60);  
    elbow.write(40);  
    gripper.write(85);
    door.write(160);

    delay(1000);
}

void loop() {
    if (Serial.available() > 0) {
        char command = Serial.read();
        if (command == 'S') {
            operateArm();
            Serial.write('D'); // Notify chassis to resume
        }
    }
}

void moveServoGradually(Servo &servo, int start, int end, int stepDelay) {
    int step = (start < end) ? 1 : -1;
    for (int pos = start; pos != end + step; pos += step) {
        servo.write(pos);
        delay(stepDelay);
    }
    servo.write(end);
}

void operateArm() {
    openDoor();
    pickUpBox();
    closeDoor();
}

void openDoor() {
    moveServoGradually(door, 160, 120, 20);
    delay(500);
}

void closeDoor() {
    moveServoGradually(door, 120, 160, 20);
    delay(500);
}

void pickUpBox() {
    moveServoGradually(base, 180, 90, 40);
    delay(500);
    moveServoGradually(gripper, 85, 110, 40);
    delay(500);
    moveServoGradually(shoulder, 60, 130, 40);
    moveServoGradually(shoulder, 130, 180, 40);
    delay(500);
    moveServoGradually(gripper, 110, 85, 40);
    delay(500);
    moveServoGradually(shoulder, 180, 60, 40);
    moveServoGradually(elbow, 40, 110, 40);
    delay(500);
    moveServoGradually(base, 90, 0, 40);
    delay(500);
    moveServoGradually(gripper, 85, 110, 40);
    delay(500);
    moveServoGradually(base, 0, 180, 30);
    moveServoGradually(shoulder, 60, 60, 30);
    moveServoGradually(elbow, 110, 40, 30);
    moveServoGradually(gripper, 110, 85, 30);  
    delay(500);
}
