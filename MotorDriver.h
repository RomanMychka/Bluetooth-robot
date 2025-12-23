#include <Arduino.h>
#include <AFMotor_R4.h>



class MotorDriver {

private :

    int backLedPin = A0;
    int headingLedPin = A1;
    int buzPin = 2;

    int lowbatteryLedPin = A2;
    int frontParktronicPin = A4;
    int backParktronicPin = A5; 

    int valSpeed = 0;
    bool isHeadLightsOn = false;

    unsigned long long previousBuzMillis = 0;
    const int intervaBuzMS = 200;

    unsigned long long previousBlinkMillis = 0;
    const int blinkIntervalMS = 500;
    bool isBlinkOn = false;

    AF_DCMotor& MotorM1;
    AF_DCMotor& MotorM2;
    AF_DCMotor& MotorM3;
    AF_DCMotor& MotorM4;

void MoveBack() {
    MotorM2.run(FORWARD);
    MotorM1.run(BACKWARD);
    MotorM3.run(BACKWARD);
    MotorM4.run(FORWARD);
}

void MoveForward() {
    MotorM2.run(BACKWARD);
    MotorM1.run(FORWARD);
    MotorM3.run(FORWARD);
    MotorM4.run(BACKWARD);
}

void TurnRight() {
    MotorM2.run(BACKWARD);
    MotorM1.run(FORWARD);
    MotorM3.run(BACKWARD);
    MotorM4.run(FORWARD);
}

void TurnLeft() {
    MotorM2.run(FORWARD);
    MotorM1.run(BACKWARD);
    MotorM3.run(FORWARD);
    MotorM4.run(BACKWARD);
}

void MoveForwardRight() {
    MotorM2.run(BACKWARD);
    MotorM1.run(FORWARD);
    MotorM3.run(FORWARD);
    MotorM4.run(RELEASE);
}

void MoveForwardLeft() {
    MotorM2.run(BACKWARD);
    MotorM1.run(RELEASE);
    MotorM3.run(FORWARD);
    MotorM4.run(BACKWARD);
}

void MoveBackwardRight() {
    MotorM2.run(FORWARD);
    MotorM1.run(BACKWARD);
    MotorM3.run(RELEASE);
    MotorM4.run(FORWARD);
}

void MoveBackwardLeft() {
    MotorM2.run(RELEASE);
    MotorM1.run(BACKWARD);
    MotorM3.run(BACKWARD);
    MotorM4.run(FORWARD);
}

void Stop() {
    MotorM2.run(RELEASE);
    MotorM1.run(RELEASE);
    MotorM3.run(RELEASE);
    MotorM4.run(RELEASE);
}


public :
    MotorDriver(AF_DCMotor& m1, AF_DCMotor& m2, AF_DCMotor& m3, AF_DCMotor& m4)
    : MotorM1(m1), MotorM2(m2), MotorM3(m3), MotorM4(m4) {
        pinMode(backLedPin, OUTPUT);
        pinMode(headingLedPin, OUTPUT);
        pinMode(buzPin, OUTPUT);
        pinMode(lowbatteryLedPin, INPUT);
        pinMode(frontParktronicPin, INPUT);
        pinMode(backParktronicPin, INPUT);
    }

    void setPerepherialPins(int backLed, int headingLed, int buz, int lowbatteryLed, int frontParktronic, int backParktronic) {
        this->backLedPin = backLed;
        this->headingLedPin = headingLed;
        this->buzPin = buz;
        this->lowbatteryLedPin = lowbatteryLed;
        this->frontParktronicPin = frontParktronic;
        this->backParktronicPin = backParktronic;
    }

    void setSpeed(int speed) {
        this->valSpeed = speed;
        MotorM1.setSpeed(speed);
        MotorM2.setSpeed(speed);
        MotorM3.setSpeed(speed);
        MotorM4.setSpeed(speed);
    }

    bool comandControl(char command, bool isBlockedFront = false, bool isBlockedBack = false) {
        if (isBlockedFront == false) {
            switch (command) {
            case 'F':
                MoveForward();
                break;
            case 'Q':
                MoveForwardRight();
                break;
            case 'E':
                MoveForwardLeft();
                break;

            }
        }

        if (isBlockedBack == false) {
            switch (command) {
            case 'B':
                MoveBack();
                break;
            case 'Z':
                MoveBackwardLeft();
                break;
            case 'C':
                MoveBackwardRight();
                break;
            }
        }

        else if (isBlockedFront == true || isBlockedBack == true) {
            digitalWrite(buzPin, LOW);
            return false; // Movement blocked
        }


        switch (command) {
            case 'R':
                TurnRight();
                break;
            case 'L':
                TurnLeft();
                break;
            case 'S':
                Stop();
                break;
            default:
                return false;
        }
    }

    char comandReceive() {
        if (Serial.available() > 0) {
            char command = Serial.read();
            return command;
        }
        return '\0'; // No command received
    }

    bool isMoveBlocked(int parktronicPin, int activeState) {
        return digitalRead(parktronicPin) == activeState;
    }

    // Battery level check (returns batery percentage)
    bool isBatteryLow(int batteryPin) {
        return(map(analogRead(lowbatteryLedPin), 0, 1023, 0, 100));
    }

    

    void robotControl() {
        // receive command
        char command = comandReceive();
        // process movement command
        if (command != '\0') {
            comandControl(command);
        }

        // control heading LED
        if (command == 'U') {
            digitalWrite(headingLedPin, HIGH);
        } else if (command == 'u') {
            digitalWrite(headingLedPin, LOW);
        }

        // run noise on buzzer for 200 ms
        if (command == 'Y') {
            digitalWrite(buzPin, LOW);
            if (millis() - previousBuzMillis >= intervaBuzMS) {
                previousBuzMillis = millis();
                digitalWrite(buzPin, HIGH);
            }
        }

        // check battery level
        if (isBatteryLow(lowbatteryLedPin) < 80) {
            if (millis() - previousBlinkMillis >= blinkIntervalMS) {
            previousBlinkMillis = millis();
            digitalWrite(headingLedPin, isBlinkOn ? HIGH : LOW);
            digitalWrite(backLedPin, isBlinkOn ? LOW : HIGH);
            isBlinkOn = !isBlinkOn;
            }
        }

    }
};

