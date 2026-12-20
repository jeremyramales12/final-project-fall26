// Checks if the os is windows 64 bit or not and if not then use simulation mode
#ifdef _WIN64 // restrict compatibility to windows  64 bit  systems cause thats my build
#include "SerialReader.h"
#include <windows.h>
#include <sstream>
#include <iostream>
using namespace std;

// https://www.xanthium.in/serial-port-communication-with-microcontroller-programming-using-win32-win64-native-api
// https://github.com/xanthium-enterprises/serial-port-programming-tutorial-win32-api?
// https://learn.microsoft.com/en-us/windows/win32/devio/configuring-a-communications-resource

SerialReader::SerialReader() {
    serialPort = nullptr;
}

SerialReader::~SerialReader() {
    if (serialPort != nullptr) {
        CloseHandle(serialPort);
    }
}

bool SerialReader::connect(const std::string& port) {
    // open  the COM port
    string portName = "\\\\.\\" + port;

    serialPort = CreateFileA(portName.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0, nullptr, OPEN_EXISTING, 0, nullptr);

    // Check if the connection  failed
    if (serialPort == INVALID_HANDLE_VALUE) {
        serialPort = nullptr;
        return false;
    }

    // Retrieve the current  communication setting
    DCB settings = {};
    settings.DCBlength = sizeof(settings);

    if (!GetCommState(serialPort, &settings)) {
        CloseHandle(serialPort);
        serialPort = nullptr;
        return false;
    }

    // Match the ESP32 communication settings
    settings.BaudRate = CBR_115200;
    settings.ByteSize = 8;
    settings.StopBits = ONESTOPBIT;
    settings.Parity = NOPARITY;

    // apply the settings
    if (!SetCommState(serialPort, &settings)) {
        CloseHandle(serialPort);
        serialPort = nullptr;
        return false;
    }

    // prevent the program from freezing while  reading
    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout = MAXDWORD;

    if (!SetCommTimeouts(serialPort, &timeouts)) {
        CloseHandle(serialPort);
        serialPort = nullptr;
        return false;
    }

    return true;
}

bool SerialReader::readData(float& angle, float& distance) {
    // check if we are connected
    if (serialPort == nullptr) {
        return false;
    }

    char character;
    DWORD bytesRead; // stores the number of  bytes successfully read this is windows built in way of store 32 bit integers

    // read incoming data one character  at a time
    while (ReadFile(serialPort, &character, 1,
                    &bytesRead, nullptr) && bytesRead > 0) {

        // a newline  indicates a complete measurement
        if (character == '\n') {

            stringstream ss(buffer);
            char comma;

            buffer.clear();

            // separate the angle and distance
            if (ss >> angle >> comma >> distance && comma == ',') {
                return true;
            }
        }

        // store incoming characters in  the buffer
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

SerialReader::SerialReader() {
    serialPort = nullptr;
}

SerialReader::~SerialReader() {
}

bool SerialReader::connect(const std::string& port) {
    return false;
}

bool SerialReader::readData(float& angle, float& distance) {
    return false;
}

#endif