#include "UltrasonicSensor.h"

// MEASUREMENT AND POLAR COORDINATE CALCULATIONS

// Our ultrasonic module (hc-sr04) has a finite measurement range between 2 and 400 centimeters

bool Measurement::isValid() const {
    return distance >= 2 && distance <= 400;
}

// the ultrasonic sensor gives us a distance and the servo gives us an angle.
// together, these form a polar coordinate (r, theta).
// we can use trig to determine the horizontal position of the detected object.

// x = r * cos(theta)

float Measurement::getX() const {

    // c++ trigonometric functions expects radians
    float radians = angle * PI / 180.0f;

    return distance * cos(radians);
}

// We use the same approach to determine the vertical position of the object

// y = r * sin(theta)

float Measurement::getY() const {

    float radians = angle * PI / 180.0f;

    return distance * sin(radians);
}

// ULTRASONIC SENSOR

// Initialize the sensor's pins and measurement interval
// we had to code this using a initializer list because we  used const for our  pins
// source: https://learn.microsoft.com/en-us/cpp/cpp/constructors-cpp?view=msvc-170
UltrasonicSensor::UltrasonicSensor(
    int trigPin,
    int echoPin,
    uint32_t pingInterval
)
    : trigPin(trigPin),
      echoPin(echoPin),
      pingInterval(pingInterval)
{
}

void UltrasonicSensor::begin() {

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    digitalWrite(trigPin, LOW);

    // whenever the echo pin changes between HIGH and LOW, the esp32 automatically calls our interrupt function
    // This allows the servo to continue moving while we wait for sound to travel to an object and return.

    attachInterruptArg(echoPin, onEcho, this, CHANGE);

    lastPing = millis();
}

// INTERRUPT HANDLER

void IRAM_ATTR UltrasonicSensor::onEcho(void* context) {

    // Retrieve the sensor object that triggered the interrupt
    UltrasonicSensor& sensor =
        *static_cast<UltrasonicSensor*>(context);

    uint32_t currentTime = micros();

    bool HIGHsignal = digitalRead(sensor.echoPin) == HIGH;

    portENTER_CRITICAL_ISR(&sensor.lock);

    // ignoring signals when we aren't expecting a measurement

    if (sensor.armed) {

        if (HIGHsignal) {

            // the echo pulse has started
            sensor.riseTime = currentTime;
            sensor.detectedRise = true;
        }

        else if (sensor.detectedRise) {

            // the pulse has ended subtbract the starting
            // time gives us its duration in microseconds

            sensor.echoDuration =
                currentTime - sensor.riseTime;

            sensor.armed = false;
        }
    }

    portEXIT_CRITICAL_ISR(&sensor.lock);
}

// TRIGGERING THE SENSOR

void UltrasonicSensor::trigger(
    uint32_t currentTime,
    int angle
) {

    lastPing = currentTime;

    // remember where we were pointing when we sent the pulse
    pingAngle = angle;

    waiting = true;

    // clear the previous measurement before starting another

    portENTER_CRITICAL(&lock);

    echoDuration = 0;
    detectedRise = false;
    armed = true;

    portEXIT_CRITICAL(&lock);

    // A 10 ms trigger pulse starts a measurement

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
}

// DISTANCE CALCULATION

float UltrasonicSensor::calculateDistance(
    uint32_t duration
) const {

    // sound travels approx 0.0343 cm per ms
    // since sound travels to the object and back we divide the total distance by two.
    
    // dividing the time by 58 is a common approx of this calculation for the ultrasonic sensor.
    // source: https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf (pg 2)

    return duration / 58.0f;
}

// UPDATING THE SENSOR

bool UltrasonicSensor::update(
    uint32_t currentTime,
    int angle,
    Measurement& result
) {

    uint32_t elapsed = currentTime - lastPing;

    // start a new measurement once enough time has passed.

    if (!waiting) {

        if (elapsed >= pingInterval) {
            trigger(currentTime, angle);
        }

        return false;
    }

    // retrieve the measurement recorded by the interrupt

    portENTER_CRITICAL(&lock);

    uint32_t duration = echoDuration;

    // stops waiting if we received an echo or if 30 ms have passed without a response

    bool finished = duration != 0 || elapsed >= 30;

    if (finished) {
        armed = false;
    }

    portEXIT_CRITICAL(&lock);

    if (!finished) {
        return false;
    }

    waiting = false;

    // store the completed measurement in the structure that was passed into this function

    result.angle = pingAngle;
    result.distance = calculateDistance(duration);

    // we use -1 to equal an invalid measurement to the graphical radar app.

    if (!result.isValid()) {
        result.distance = -1;
    }

    return true;
}
