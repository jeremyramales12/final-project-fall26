#ifndef ultrasonic_sensor_h
#define ultrasonic_sensor_h

#include <Arduino.h>


// each measurement stores the angle of the servo and the distance measured at that specific angle
// we use a struct to group related data together since its variables are public by default unlike a class
// Documentation/Source: https://learn.microsoft.com/en-us/cpp/cpp/struct-cpp?view=msvc-180
struct Measurement {

    int angle;
    float distance;

    // checks whether the sensor detected a valid object
    bool isValid() const;
};

class UltrasonicSensor {

private:

    const int trigPin;
    const int echoPin;

    // how often we send out an ultrasonic pulse.
    const uint32_t pingInterval;

    uint32_t lastPing = 0;

    // the servo can move while we're waiting for a response
    // we save its angle when we send out the pulse
    int pingAngle = 90;

    bool waiting = false;

    // These variables help us keep track of the sensor's response while the servo continues moving

    // We use volatile because the interrupt can change these
    // variables while the rest of our program is running
    // source: https://docs.arduino.cc/tutorials/opta/getting-started-with-interrupts
    volatile uint32_t riseTime = 0;
    volatile uint32_t echoDuration = 0;

    volatile bool armed = false;
    volatile bool detectedRise = false;

    // thos lock prevents the main code and the interrupt from accessing shared data at the same time
    // source: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/freertos_idf.html
    portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;

    // handles changes in the voltage of the echo pin
    static void IRAM_ATTR onEcho(void* context);

    // sends a sound pulse from the ultrasonic sensor
    void trigger(uint32_t currentTime, int angle);

    // converts the travel time of sound into centimeters
    float calculateDistance(uint32_t duration) const;

public:

    UltrasonicSensor(int trigPin, int echoPin,
    uint32_t pingInterval);

    void begin();

    // returns true whenever a new measurement is available. Since we want to  modify the original measurement and  not copy it we pass by reference so the  original var in radar.ino updates
    bool update(uint32_t currentTime,
    int angle,
    Measurement& result);
};

#endif
