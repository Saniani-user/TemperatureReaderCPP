#pragma once
#include "Devices/SHT31/Temperature.h"
#include "Devices/SHT31/Humidity.h"

class SenderMSG
{
public:
    static void checkMessage();
    

private:
    static size_t printCounter;
    static const size_t MAX_PRINT_COUNT;
    static void makeAndSendMessage();
    static void sendMessage(char temperature[12], char humidity[12]);
    static void formatValue(char *outBuf, size_t bufSize, float data);
};