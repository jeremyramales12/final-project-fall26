#ifndef Servo_Controller_h
#define Servo_Controller_h

#include <Arduino.h>
#include <ESP32Servo.h>

// Library: https://github.com/madhephaestus/ESP32Servo

class ServoController {

private:

    // We use this object to communicate with the servo motor
    Servo motor;

    // these values determine where the servo is connected and how far it is allowed to rotate
    const int pin;
    const int minAngle;
    const int maxAngle;

    // the servo starts in the middle of its rotation range
    int angle = 90;

    // -1 moves toward the minimum angle.
    // 1 moves toward the maximum angle.
    int direction = -1;

    // these two vars determine how fast the servo moves
    const int stepSize;
    const uint32_t stepInterval;

    // keep track of the last time we moved the servo
    uint32_t lastStep = 0;

public:

    // Constructor
    ServoController(int pin, int minAngle, int maxAngle,
    int stepSize, uint32_t stepInterval);

    // sets up the servo.
    void begin();

    // checks whether it is time to move the servo again
    void update(uint32_t currentTime);

    // getter function that returns the angle we most recently sent to the servo
    int getAngle() const;
};

#endif
