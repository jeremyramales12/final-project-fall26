#include <iostream>
#include "raylib.h"

int main() {
    
    InitWindow(1500, 750, "Black Background");
    SetTargetFPS(60);

    Vector2 center = {640.0f, 640.0f}; // sets center point of radar


    float angle = 180.0f; // this is used to set the sweeping line to start at 180 degrees
    int direction = 1; // 1 moves right, -1 moves left

    while (!WindowShouldClose()) {
        BeginDrawing(); // starts the animation

        ClearBackground(BLACK); // draws the black background


        // these DrawCircleSectorLines() lines of code draw the semicircle radar with distance  rings
        DrawCircleSectorLines(center, 600.0f, 180.0f, 360.0f, 36, GREEN);
        DrawCircleSectorLines(center, 500.0f, 180.0f, 360.0f, 36, GREEN);
        DrawCircleSectorLines(center, 400.0f, 180.0f, 360.0f, 36, GREEN);
        DrawCircleSectorLines(center, 300.0f, 180.0f, 360.0f, 36, GREEN);
        DrawCircleSectorLines(center, 200.0f, 180.0f, 360.0f, 36, GREEN);

        // these DrawLine() lines of code draw the angular grid lines every 15 degrees
        DrawLine(640, 640, 1220, 485, GREEN);
        DrawLine(640, 640, 1160, 340, GREEN);
        DrawLine(640, 640, 1064, 216, GREEN);
        DrawLine(640, 640, 940, 120, GREEN);
        DrawLine(640, 640, 795, 60, GREEN);
        DrawLine(640, 640, 640, 40, GREEN);
        DrawLine(640, 640, 485, 60, GREEN);
        DrawLine(640, 640, 340, 120, GREEN);
        DrawLine(640, 640, 216, 216, GREEN);
        DrawLine(640, 640, 120, 340, GREEN);
        DrawLine(640, 640, 60, 485, GREEN);

        // changes angle slightly based on speed, direction, and frame time
        angle += 90.0f * direction * GetFrameTime(); 


        if (angle >= 360.0f) { // checks if sweeping line reached 360 degrees
            angle = 360.0f;
            direction = -1;
        }
        else if (angle <= 180.0f) { // checks if sweeping line reached 180 degrees
            angle = 180.0f;
            direction = 1;
        }

        // draws the sweeping line
        DrawCircleSectorLines(center, 600.0f, angle, angle, 1, GREEN);

        EndDrawing();
    }

    CloseWindow();


    return 0;
}