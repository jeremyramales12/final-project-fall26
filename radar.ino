#include "ServoController.h"
#include "UltrasonicSensor.h"

/*
    project: Ultrasonic Radar System

    The esp32 controls a servo motor and an ultrasonic sensor to scan for objects within a specified range.

    measurements are transmitted through usb serial communication to a separate  c++ app using raylib for the visuals

    AI assistance:
    ChatGPT, December 18, 2026.
    Assisted with the math calculations and provided me with a good overview of sound speed and the trig, complemented with my calc 2  knowledge and chem.

    external sources:

    ESP32Servo Library:
    https://github.com/madhephaestus/ESP32Servo

    esp32 GPIO and Interrupt Documentation:
    https://docs.espressif.com/projects/arduino-esp32/en/latest/api/gpio.html

    Arduino Language Reference:
    https://docs.arduino.cc/language-reference/

    Ultrasonic documentation:
    https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf 

    Initializers in c++: 
    https://learn.microsoft.com/en-us/cpp/cpp/constructors-cpp?view=msvc-170  
*/

// HARDWARE CONFIGURATION
const int SERVO_PIN = 13;
const int TRIG_PIN = 14;
const int ECHO_PIN = 27;

// RADAR CONFIGURATION
const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180;

const int STEP_SIZE = 3;
const int STEP_INTERVAL = 20;

const int PING_INTERVAL = 60;


// OBJECT CREATION
ServoController radarServo(
    SERVO_PIN,
    MIN_ANGLE,
    MAX_ANGLE,
    STEP_SIZE,
    STEP_INTERVAL
);

// this ultrasonic object passes prigger pin, echo pin, and measurement interval to its constructor
UltrasonicSensor ultrasonic(
    TRIG_PIN,
    ECHO_PIN,
    PING_INTERVAL
);

// TRANSMITTING DATA
void sendMeasurement(const Measurement& reading) {

    // each measurement begins with the servo's angle
    Serial.print(reading.angle);
    Serial.print(",");

    // sends the distance if the measurement is valid
    if (reading.isValid()) {
        Serial.print(reading.distance, 1);
    } else {
        Serial.print(-1);
    }

    // A newline tells raylib that this measurement is complete
    Serial.println();
}

// INITIAL SETUP
void setup() {
    Serial.begin(115200); //  the baud rate we're using which is really fast and sufficient for this project.

    radarServo.begin(); // intializes servo motor, ready to move
    ultrasonic.begin(); // initializes the ultrasonic sensor to measure distances
}

// MAIN PROGRAM
void loop() { // repeats while ESP32 is running
    uint32_t currentTime = millis();

    // Update the servo's position independently of whether the ultrasonic sensor has received an echo.

    radarServo.update(currentTime);

    // Create a structure to store the next completed reading.
    Measurement reading;

    // only transmit information when a new measurement has actually been completed

    // passes the current time, current servo angle, and reading structure
    if (ultrasonic.update(
            currentTime,
            radarServo.getAngle(),
            reading
        )) {

        sendMeasurement(reading); // sends new masurement to the computer if it is ready
    }
    delay(1); // short delay before repeating the loop
}
