#include "ServoController.h"

// We initialize the servo's settings when we create the object
// this allows us to change the configuration from Radar.ino

// we had to code this using a initializer list because we  used const for our  pin  and angle
// source: https://learn.microsoft.com/en-us/cpp/cpp/constructors-cpp?view=msvc-170

// constructor that receives pin, min and max angle, movement step size and time interval
ServoController::ServoController(
    int pin,
    int minAngle,
    int maxAngle,
    int stepSize,
    uint32_t stepInterval
)
    : pin(pin),
      minAngle(minAngle),
      maxAngle(maxAngle),
      stepSize(stepSize),
      stepInterval(stepInterval)
{
}

// setting up the servo before we start scanning

void ServoController::begin() {

    // our servo receives control pulses 50 times per second
    motor.setPeriodHertz(50);

    // these are the pulse widths we used and found it best through trial and  error
    motor.attach(pin, 1000, 2000);

    // starts at the center so the radar begins facing forward
    motor.write(angle);

    // gives the servo enough time to reach its starting position
    delay(1500);

    lastStep = millis();
}

// This function controls the continuous back and forth movement

void ServoController::update(uint32_t currentTime) {

    // if enough time hasn't passed we leave the function early
    // this gives the ultrasonic sensor time to run independently

    if (currentTime - lastStep < stepInterval) {
        return;
    }

    lastStep = currentTime;

    // multiplying by direction allows us to use the same calculation for both clockwise and counterclockwise movement

    angle += direction * stepSize;

    // reverse direction when we reach either endpoint
    // we also correct the angle in case our step goes past it

    if (angle >= maxAngle) {
        angle = maxAngle;
        direction = -1;
    }

    else if (angle <= minAngle) {
        angle = minAngle;
        direction = 1;
    }

    motor.write(angle);
}

// other parts of the program need to know where the servo is angled, but they shouldn't modify its angle directly.

int ServoController::getAngle() const {
    return angle;
}
