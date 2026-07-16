#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
using namespace std;
const int enA = 10; // Enable1 L298 Pin
const int in1 = 9;  // Motor1 L298 Pin
const int in2 = 8;  // Motor1 L298 Pin
const int in3 = 7;  // Motor2 L298 Pin
const int in4 = 6;  // Motor2 L298 Pin
const int enB = 5;  // Enable2 L298 Pin
const int ir_R = A0;
const int ir_F = A1;
const int ir_L = A2;
const int servo = A4;
const int pump = A5;
const int Speed = 160; // Write The Duty Cycle 0 to 255 Enable for Motor Speed
int s1, s2, s3;
void setup() {
    // put your setup code here, to run once
    cout << "Serial communication started at 9600bps" << endl;
    // declare fire sensor pin as input
    cout << "Fire sensor pin declared as input" << endl;
    // declare as output for L298 Pin
    cout << "L298 Pin declared as output" << endl;
    // declare as output for servo
    cout << "Servo pin declared as output" << endl;
    // declare as output for pump
    cout << "Pump pin declared as output" << endl;
    // initialize servo
    for (int angle = 90; angle <= 140; angle += 5) {
        servoPulse(servo, angle);
    }
    for (int angle = 140; angle >= 40; angle -= 5) {
        servoPulse(servo, angle);
    }
    for (int angle = 40; angle <= 95; angle += 5) {
        servoPulse(servo, angle);
    }
    // initialize motor speed
    analogWrite(enA, Speed);
    analogWrite(enB, Speed);
    delay(500);
}
void loop() {
    s1 = analogRead(ir_R);
    s2 = analogRead(ir_F);
    s3 = analogRead(ir_L);
    //=============================================================
    // Auto Control
    //=============================================================
    cout << "Sensor Readings: " << s1 << "\t" << s2 << "\t" << s3 << endl;
    delay(50);
    if (s1 < 250) {
        Stop();
        digitalWrite(pump, 1);
        for (int angle = 90; angle >= 40; angle -= 3) {
            servoPulse(servo, angle);
        }
        for (int angle = 40; angle <= 90; angle += 3) {
            servoPulse(servo, angle);
        }
    }
    else if (s2 < 350) {
        Stop();
        digitalWrite(pump, 1);
        for (int angle = 90; angle <= 140; angle += 3) {
            servoPulse(servo, angle);
        }
        for (int angle = 140; angle >= 40; angle -= 3) {
            servoPulse(servo, angle);
        }
        for (int angle = 40; angle <= 90; angle += 3) {
            servoPulse(servo, angle);
        }
    }
    else if (s3 < 250) {
        Stop();
        digitalWrite(pump, 1);
        for (int angle = 90; angle <= 140; angle += 3) {
            servoPulse(servo, angle);
        }
        for (int angle = 140; angle >= 90; angle -= 3) {
            servoPulse(servo, angle);
        }
    }
    else if (s1 >= 251 && s1 <= 700) {
        digitalWrite(pump, 0);
        backword();
        this_thread::sleep_for(chrono::milliseconds(100));
        turnRight();
        this_thread::sleep_for(chrono::milliseconds(200));
    }
    else if (s2 >= 251 && s2 <= 800) {
        digitalWrite(pump, 0);
        forword();
    }
    else if (s3 >= 251 && s3 <= 700) {
        digitalWrite(pump, 0);
        backword();
        this_thread::sleep_for(chrono::milliseconds(100));
        turnLeft();
        this_thread::sleep_for(chrono::milliseconds(200));
    }
    else {
        digitalWrite(pump, 0);
        Stop();
    }

    this_thread::sleep_for(chrono::milliseconds(10));
}

void servoPulse(int pin, int angle) {
    int pwm = (angle * 11) + 500
