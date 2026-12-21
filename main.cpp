#include <iostream>
#include "raylib.h"
#include <iomanip>
#include <cmath>
#include <vector>
#include <string>
#include "SerialReader.h"
using namespace std;

// stores information about each detected object. We're using  the struct here since all members are public and there's no private members.
// Source: https://learn.microsoft.com/en-us/cpp/cpp/struct-cpp?view=msvc-180
struct Detection {
    float angle;
    float distance;
    double timestamp;
};

int main() {
    
    InitWindow(1500, 750, "Black Background");
    SetTargetFPS(60);

    Vector2 center = {640.0f, 640.0f}; // sets center point of radar

    // serial reader object that communicates with ESP32
    SerialReader ESP;

    // radar dimensions
    const float RADIUS = 600.0f;
    const float MAX_DISTANCE = 10.0f;
    float angle = 90.0f;
    float distance = -1.0f; 

    // this if else statement checks if the ESP32 successfully connects
    bool simulationMode = !ESP.connect("COM6");
    if (!simulationMode) {
        cout << "Connected to the esp32" << endl;
    }
    else {
        cout << "esp32 not connected. Starting simulation mode." << endl;
    }

    vector<Detection> detections; // this will store previous ultrasonic detections
    vector<Detection> sweepHistory; // this will store the previous positions of the sweeping  line

    // vars used when the  esp32 isn't connected
    int simAngle = 0;
    int simDirection = 1;
    double lastSimPing = 0;
    const double SIM_INTERVAL = 0.06;
    
    while (!WindowShouldClose()) {

        // outputs angle and distance of incoming sensor data from ESP32
        bool newMeasurement = false;

        if (simulationMode) {
            if (GetTime() - lastSimPing >= SIM_INTERVAL) { // checks if enough time has passed to get next simulated measurement
                lastSimPing = GetTime(); // updates time of recent simulated measurement

                simAngle += 9 * simDirection; // moves servo motor by 9 degrees

            if (simAngle >= 180) { // checks if servo motor reaches 180 degrees to change direction
                simAngle = 180;
                simDirection = -1;
            }
            else if (simAngle <= 0) { // checks if servo motor reaches 0 degrees to change direction
                simAngle = 0;
                simDirection = 1;
            }

            angle = simAngle; // updates angle with current simulated angle
            distance = -1;

            if (angle >= 27 && angle <= 45) { // simulates object at 4 cm when angle is 27 to 45 degrees
                distance = 4;
            }
            else if (angle >= 81 && angle <= 99) { // simulates object at 6 cm when angle is 81 to 99 degrees
                distance = 6;
            }
            else if (angle >= 135 && angle <= 153) { // simulates object at 8 cm when angle is 135 to 153 degrees
                distance = 8;
            }

            newMeasurement = true; // new simulated measurement available
            }
        }
        else { // this runs when the ESP32 is connected (live mode)
            newMeasurement = ESP.readData(angle, distance); // reads angle and distance
        }
        if (newMeasurement) { // checks if new masurement was received

            sweepHistory.push_back({angle, distance, GetTime()}); // appends radar angle, distance, and time to sweepHistory

            if (distance >= 2 && distance <= MAX_DISTANCE) { // checks if object was detected within distance range
                detections.push_back({angle, distance, GetTime()});

                // outputs stored detections and measurements
                cout << "Stored detections: " << detections.size()
                << " | Angle: " << detections.back().angle
                << " | Distance: " << detections.back().distance
                << " cm" << endl;
            }
        }
        
        // removes the detections that are more than 1 second old
        while (!detections.empty()) {
            if (GetTime() - detections[0].timestamp > 1.0) {
                detections.erase(detections.begin());
            }
            else {
                break;
            }
        }

        // removes sweep positions older than 0.5 seconds
        while (!sweepHistory.empty()) {
            if (GetTime() - sweepHistory[0].timestamp > 0.5) {
                sweepHistory.erase(sweepHistory.begin());
            }
            else {
                break;
            }
        }

        BeginDrawing(); // starts the animation

        ClearBackground(BLACK); // draws the black background

        // checks if radar is in simulation mode or live mode
        if (simulationMode) {
            DrawText("SIMULATION MODE", 20, 20, 24, YELLOW);
        }
        else {
            DrawText("LIVE RADAR", 20, 20, 24, GREEN);
        }

        // draws the semicircular distance  rings
        for (int radius = 100; radius <= RADIUS; radius += 100) {
            DrawCircleSectorLines(center, radius, 180, 360, 36, GREEN);
        }

        // draws the angular grid lines every 15 degrees
        for (int degree = 0; degree <= 180; degree += 15) {

            float radians = degree * DEG2RAD;

            float x = center.x + RADIUS * cos(radians);
            float y = center.y - RADIUS * sin(radians);

            DrawLine(center.x, center.y, x, y, GREEN);
        }

        // draws previous sweep positions with fading/opacity  decreasing
        for (int i = 0; i < sweepHistory.size(); i++) {

            float radians = sweepHistory[i].angle * DEG2RAD;

            Vector2 point = {
                center.x + RADIUS * cos(radians),
                center.y - RADIUS * sin(radians)
            };

            float age = GetTime() - sweepHistory[i].timestamp;
            float opacity = 1.0f - age / 0.5f;

            DrawLineEx(center, point, 3.0f, Fade(GREEN, opacity));
        }

         // converts the servo angle into radians
        float radians = angle * DEG2RAD;

        // calculates the endpoint of the sweeping line
        Vector2 endpoint = {
            center.x + RADIUS * cos(radians),
            center.y - RADIUS * sin(radians)
        };

        // draws the  sweeping line using the actual servo angle
        DrawLineEx(center, endpoint, 3.0f, GREEN);

        // draws all recent object detections stored in the vector
        for (int i = 0; i < detections.size(); i++) {

            float radians = detections[i].angle * DEG2RAD;

            float pixelDistance = detections[i].distance * RADIUS / MAX_DISTANCE;

            Vector2 object = {
                center.x + pixelDistance * cos(radians),
                center.y - pixelDistance * sin(radians)
            };

            Vector2 outerPoint = {
                center.x + RADIUS * cos(radians),
                center.y - RADIUS * sin(radians)
            };

            float age = GetTime() - detections[i].timestamp;
            float opacity = 1.0f - age / 1.0f;

            DrawLineEx(object, outerPoint, 5.0f, Fade(RED, opacity));
        }

            // displays the current measurements
            DrawText(TextFormat("Angle: %.0f degrees", angle), 1075, 100, 20, GREEN);

            DrawText(TextFormat("Distance: %.1f cm", distance), 1075, 140, 20, GREEN);

        EndDrawing();
    }


    CloseWindow(); // closes window after program is exited


    return 0;
}