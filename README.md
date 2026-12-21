# Final Project Fall 2026 CSC103 (Ultrasonic Radar Project) 

## Project Structure/Timeline
- Tinkercad simulation + arduino code (12/11 - 12/16)
- GUI code for the sonar system via raylib/cmake (12/11 - 12/16)
- Hardware assembly (connections, uploading code, etc) (12/16-12/17)
- Connecting everything together and refactoring code (12/17 - 12/19)

## Responsibilities/Roles
- Aoanul: Hardware development (assembly and arduino code)
- Jeremy: GUI Code via raylib and cmake
PS: Responsibilities are not 100% separate we'll still help each other out with our respective parts.

## Sources

### Hardware and Arduino
- [Ultrasonic sensor pin layout and voltage divider](https://learn.adafruit.com/ultrasonic-sonar-distance-sensors/pinouts)
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [ESP32 GPIO and Interrupt Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/gpio.html)
- [Arduino Language Reference](https://docs.arduino.cc/language-reference/)
- [HC-SR04 Ultrasonic Sensor Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)

### C++ and Serial Communication
- [Constructor Initializer Lists in C++](https://learn.microsoft.com/en-us/cpp/cpp/constructors-cpp?view=msvc-170)
- [Struct Keyword in C++](https://learn.microsoft.com/en-us/cpp/cpp/struct-cpp?view=msvc-180)
- [C++ Vectors](https://cplusplus.com/reference/vector/vector/)
- [C++ Stringstream](https://cplusplus.com/reference/sstream/stringstream/)
- [Serial Port Communication Using Win32/Win64 API](https://www.xanthium.in/serial-port-communication-with-microcontroller-programming-using-win32-win64-native-api)
- [Win32 Serial Port Programming Examples](https://github.com/xanthium-enterprises/serial-port-programming-tutorial-win32-api)
- [Microsoft Documentation: Configuring a Communications Resource](https://learn.microsoft.com/en-us/windows/win32/devio/configuring-a-communications-resource)

### GUI and Build Tools
- [Raylib Cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [Raylib GitHub Repository](https://github.com/raysan5/raylib)
- [CMake FetchContent Documentation](https://cmake.org/cmake/help/latest/module/FetchContent.html)
- [MSYS2 Documentation](https://www.msys2.org/docs/)

### AI Assistance

ChatGPT was used throughout development to assist with understanding ultrasonic distance calculations, polar to cartesian coordinate conversions, and serial communication researching.
  
## Notes:
- The Tinkercad schematic aren't 1:1 with our hardware model because tinkercad doesn't have all the parts we  used. For instance we used an esp32 board for our design, but tinkercad  doesnt have that so we substituted with an arduino nano. The  code and pin layout should still work though
- Assembly includes a  schematic of the actual electrical wiring used, a pic of the final model, and a video demonstration of the servo motor + ultrasonic
- The sweeping line visual only works when the detector is connected, so the sweeping line might be shown upside down since the detector is not connected
- If the esp32 isn't connected then the application automatically enters simulation mode. This allows the program's  visuals to be tested without the hardware
- Live radar mode is only supported on 64-bit Windows systems because our serial communication code uses the Windows API. macOS and Linux automatically use simulation mode
- Simulation mode generates fake measurements representing three stationary objects.
- The maximum detection range is currently set to 10 cm but can be adjusted through the MAX_DISTANCE constant in main.cpp
- Previous detections and sweep positions are temporarily stored in vectors and removed over time to create the fading effect we also don't want to store detections forever, but rather every time the full sweep is done (if that  makes sense)
- The default serial port is com6. This may need to be changed depending on which port the esp32 is connected to

## How to Run the Project
### Windows
1. Download or clone the repository
2. Make sure a c++ compiler, cmake, and ninja are installed and added to your PATH. We used the MSYS2 UCRT64 environment
3. Open a terminal in the project folder containing CMakeLists.txt
4. Configure and compile the project:
```bash
cmake -S . -B build -G Ninja
cmake --build build
```
5. Run the application:
```powershell
.\build\main.exe
```

### macOS
1. Download or clone the repository
2. Open a terminal in the project folder and run (need cmake installed):
```bash
cmake -S . -B build
cmake --build build
./build/main
```
The application should automatically enter simulation mode on macOS

### Simulation Mode (No Hardware Required)

If the application fails to connect to the ESP32, it automatically starts in simulation mode. This mode generates fictional angle and distance measurements representing three stationary objects

This allows users to test the radar visualization, detection storage, fading effects, and distance calculations without having access to the physical hardware

A yellow "SIMULATION MODE" label will appear on the screen to distinguish simulated measurements from actual sensor data

We created this since the project was based around Aoanul's OS (windows), so to actually demonstrate the code works we created a simulation (alongside our actual video demo)

### Live Radar Mode (Hardware Required)
Live radar mode is currently supported on my windows system (which is 64 bit like most modern day windows systems)

1. assemble the hardware using the provided electrical schematic in assembly
2. open the radar Arduino sketch in Arduino IDE
3. install the esp32 board package and ESP32Servo library
4. select the appropriate esp32 board and upload the code
5. connect the esp32 to your computer through usb
6. make sure the com port specified in main.cpp matches the actual com port of your esp32, use device manager to check.

the default com port is the com port my esp used which is com6:

```cpp
bool simulationMode = !ESP.connect("COM6");
```

7. close the arduino serial monitor before running the application.
8. compile and run the C++ application.
   
If the connection is successful, the application will display "LIVE RADAR" and receive actual measurements from the esp32

### Recompiling After Changes
After the initial CMake configuration, you only need to run:
```bash
cmake --build build
```
Then run the executable again.
