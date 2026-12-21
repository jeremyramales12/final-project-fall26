// checks if the program is being compiled with a 64-bit Windows system
#ifdef _WIN64 // restrict compatibility to windows  64 bit systems
#include "SerialReader.h"
#include <windows.h>
#include <sstream>
#include <iostream>
using namespace std;

// reference for opening, reading, and configuring serial ports using the Windows api
// https://www.xanthium.in/serial-port-communication-with-microcontroller-programming-using-win32-win64-native-api

// example implementations of serial communication between a windows PC and a microcontroller
// https://github.com/xanthium-enterprises/serial-port-programming-tutorial-win32-api

// reference for the DCB struct and configuring serial communication settings:
// https://learn.microsoft.com/en-us/windows/win32/devio/configuring-a-communications-resource

SerialReader::SerialReader() { // constructor
    serialPort = nullptr; // initialize serialPort as nullptr to indicate that no connections exists yet
}

SerialReader::~SerialReader() { // destructor that runs when SerialReader object is destroyed
    if (serialPort != nullptr) { // checks if serial port connection extists
        CloseHandle(serialPort); 
    }
}

// attmepts to connect to the ESP32 through the COM port
bool SerialReader::connect(const std::string& port) {
    // open  the COM port
    string portName = "\\\\.\\" + port;

    // opens COM port and requests permission to read data
    serialPort = CreateFileA(portName.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0, nullptr, OPEN_EXISTING, 0, nullptr);

    // Check if the connection  failed
    if (serialPort == INVALID_HANDLE_VALUE) {
        serialPort = nullptr; // resets serial port
        return false; // indicates connection failed
    }

    // retrieves the current  communication setting
    DCB settings = {};
    settings.DCBlength = sizeof(settings);

    // retrieves current communication settings of COM port
    if (!GetCommState(serialPort, &settings)) {
        CloseHandle(serialPort); // closes connection if the settings cannot be acheived
        serialPort = nullptr;
        return false;
    }

    // matches the ESP32 communication settings
    settings.BaudRate = CBR_115200;
    settings.ByteSize = 8; // number of bits tramsmitted per character
    settings.StopBits = ONESTOPBIT; // indicates end of character
    settings.Parity = NOPARITY; // disables parity checking

    // applies the communication settings
    if (!SetCommState(serialPort, &settings)) {
        CloseHandle(serialPort); // closes if the settings cannot be applied
        serialPort = nullptr;
        return false;
    }

    // prevents the program from freezing while  reading
    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout = MAXDWORD; // prevents program from waiting indefinitely

    // applies timeout settings
    if (!SetCommTimeouts(serialPort, &timeouts)) {
        CloseHandle(serialPort); // closes if timeout settings fail
        serialPort = nullptr;
        return false;
    }

    return true;
}

// reads incoming angle and distance measurements
bool SerialReader::readData(float& angle, float& distance) {
    // check if we are connected
    if (serialPort == nullptr) {
        return false;
    }

    char character;
    DWORD bytesRead; // stores the number of  bytes successfully read this is windows built in way of store 32 bit integers

    // reads incoming data one character  at a time
    while (ReadFile(serialPort, &character, 1,
                    &bytesRead, nullptr) && bytesRead > 0) {

        // a newline  indicates a complete measurement
        if (character == '\n') {

            stringstream ss(buffer);
            char comma;

            buffer.clear();

            // separates the angle and distance
            if (ss >> angle >> comma >> distance && comma == ',') {
                return true;
            }
        }

        // stores incoming characters in  the buffer
        else if (character != '\r') {
            buffer += character;
        }
    }

    // no complete measurement was received
    return false;
}


#else

#include "SerialReader.h"

// Serial communication only  works  on  windows so I added a conditional so the simulation mode  is compatible with linux and  macos

SerialReader::SerialReader() { // constructor that creates serialReader object without connection
    serialPort = nullptr;
}

SerialReader::~SerialReader() {} // destructor

bool SerialReader::connect(const std::string& port) { // always returns false since this is not a Windows implementation
    return false;
}

// always returns false since this is not a Windows implementation
bool SerialReader::readData(float& angle, float& distance) {
    return false;
}

#endif
