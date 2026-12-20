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
- [Ultrasonic sensor pin layout and voltage divider](https://learn.adafruit.com/ultrasonic-sonar-distance-sensors/pinouts)
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [ESP32 GPIO and Interrupt Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/gpio.html)
- [Arduino language reference](https://docs.arduino.cc/language-reference/)
- [HC-SR04 ultrasonic sensor datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)
- [Constructor Initializer lists in C++](https://learn.microsoft.com/en-us/cpp/cpp/constructors-cpp?view=msvc-170)
- [Struct Keyword C++](https://learn.microsoft.com/en-us/cpp/cpp/struct-cpp?view=msvc-180)
- 
## Notes:
- The Tinkercad schematic aren't 1:1 with our hardware model because tinkercad doesn't have all the parts we  used. For instance we used an esp32 board for our design, but tinkercad  doesnt have that so we substituted with an arduino nano. The  code and pin layout should still work though.
- Assembly includes a  schematic of the actual electrical wiring used, a pic of the final model, and a video demonstration of the servo motor + ultrasonic.
- The sweeping line visual only works when the detector is connected, so the sweeping line might be shown upside down since the detector is not connected.
