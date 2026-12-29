// Arduino Uno | CBIT robotic arm team project
// Transcribed from the project report. Use the pin assignments in this sketch.
#include <Servo.h>

// Servo definitions
Servo servoBase;
Servo servoShoulder;
Servo servoElbow;
Servo servoGripper;

// Joystick pins
const int joy1X = A0;
const int joy1Y = A1;
const int joy2X = A2;
const int joy2Y = A3;
const int joy1SW = 7;
const int joy2SW = 8;

// Startup angles in degrees
int angleBase = 90;
int angleShoulder = 30;
int angleElbow = 30;
int angleGripper = 30;

void setup() {
    // Servo signals: base D3, shoulder D5, elbow D6, gripper D9
    servoBase.attach(3);
    servoShoulder.attach(5);
    servoElbow.attach(6);
    servoGripper.attach(9);

    // Set initial positions
    servoBase.write(angleBase);
    servoShoulder.write(angleShoulder);
    servoElbow.write(angleElbow);
    servoGripper.write(angleGripper);

    // Joystick button pins
    pinMode(joy1SW, INPUT_PULLUP);
    pinMode(joy2SW, INPUT_PULLUP);

    Serial.begin(9600);
}

void loop() {
    // Read joystick axes
    int joy1XValue = analogRead(joy1X);
    int joy1YValue = analogRead(joy1Y);
    int joy2XValue = analogRead(joy2X);
    int joy2YValue = analogRead(joy2Y);

    // Map joystick values to servo angles
    angleBase = map(joy1XValue, 0, 1023, 0, 180);
    angleShoulder = map(joy1YValue, 0, 1023, 0, 60);
    angleElbow = map(joy2XValue, 0, 1023, 0, 60);
    angleGripper = map(joy2YValue, 0, 1023, 0, 60);

    // Write angles to servos
    servoBase.write(angleBase);
    servoShoulder.write(angleShoulder);
    servoElbow.write(angleElbow);
    servoGripper.write(angleGripper);

    // A held switch prints once per loop.
    if (digitalRead(joy1SW) == LOW) {
        Serial.println("Joystick 1 button pressed!");
    }
    if (digitalRead(joy2SW) == LOW) {
        Serial.println("Joystick 2 button pressed!");
    }

    delay(15);
}
