#ifndef SERIALREADER_H
#define SERIALREADER_H
#include <string>

class SerialReader {
    public:
        SerialReader();
        ~SerialReader();
        bool connect(const std::string& port);
        bool readData(float& angle, float& distance);
        
    private:
        void* serialPort();
        std::string buffer();
};

#endif