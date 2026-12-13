#include <Arduino.h>
#include "SenderMSG.h"
#include "Devices/SHT31/Temperature.h"
#include "Devices/SHT31/Humidity.h"
#include "Devices/TFT_ST7789/TFT.h"

size_t SenderMSG::printCounter = 0;
const size_t SenderMSG::MAX_PRINT_COUNT = 5;

void SenderMSG::checkMessage(){
    printCounter++;
    if(printCounter == MAX_PRINT_COUNT){
        makeAndSendMessage();
        printCounter = printCounter % MAX_PRINT_COUNT;
    }
    else{
        printCounter = printCounter % MAX_PRINT_COUNT;
    }
}

void SenderMSG::makeAndSendMessage(){
    float t = Temperature::calculateTemp();
    float h = Humidity::calcHumidity();

    TFT::printTempAndHumidity(t, h);

    char temperature [12];
    char humidity [12];
    formatValue(temperature, sizeof(temperature), t);
    formatValue(humidity, sizeof(humidity), h);
    sendMessage(temperature, humidity);
}

void SenderMSG::sendMessage(char temperature[12], char humidity[12])
{
    char message[64];
    snprintf(message, sizeof(message), "Temp %s °C | Humidity %s", temperature, humidity);
    Serial.println(message);
}

void SenderMSG::formatValue(char *outBuf, size_t bufSize, float data)
{
    if (data <= -999.0f)
    {
        snprintf(outBuf, bufSize, "1000.0");
    }
    else
    {
        snprintf(outBuf, bufSize, "%.2f", data);
    }
}