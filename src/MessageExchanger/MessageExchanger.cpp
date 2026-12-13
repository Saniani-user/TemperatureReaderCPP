#include <Arduino.h>
#include "MessageExchanger/MessageExchanger.h"
#include "Devices/SHT31/Temperature.h"
#include "Devices/SHT31/Humidity.h"
#include "Devices/TFT_ST7789/TFT.h"
#include "InputCommand.h"

size_t MessageExchanger::printCounter = 0;
const size_t MessageExchanger::MAX_PRINT_COUNT = 5;

#pragma region SendData
void MessageExchanger::SendData::sendPack(uint8_t *pack, int size)
{
    Serial.write(pack, size);
}
#pragma endregion

#pragma region MessageExchanger
uint8_t MessageExchanger::getCrc(const uint8_t *data, int offset, int size, uint8_t command)
{
    uint8_t crc = 0x00;
    crc ^= command;
    crc = shiftCrc(crc);
    if (data == nullptr)
    {
        return crc;
    }
    for (int i = offset; i < size; i++)
    {
        crc ^= data[i];
        crc = shiftCrc(crc);
    }
    return crc;
}

uint8_t MessageExchanger::shiftCrc(uint8_t crc)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if ((crc & 0x80) != 0)
        {
            crc = (crc << 1) ^ 0x07;
        }
        else
        {
            crc <<= 1;
        }
    }
    return crc;
}

void MessageExchanger::checkInputMessage()
{
    InputCommand::checkInputAvailable();
}

void MessageExchanger::checkAutoMessage()
{
    printCounter++;
    if (printCounter == MAX_PRINT_COUNT)
    {
        // makeAndSendMessage();
        float t = Temperature::calculateTemp();
        float h = Humidity::calcHumidity();
        AutoSender::sendData(t, h);
        TFT::printTempAndHumidity(t, h);
        printCounter = printCounter % MAX_PRINT_COUNT;
    }
    else
    {
        printCounter = printCounter % MAX_PRINT_COUNT;
    }
}
#pragma endregion


#pragma region AutoSender
void MessageExchanger::AutoSender::sendData(float t, float h)
{
    uint8_t pack[12];
    makePack(pack, t, h);
    Serial.write(pack, 12);
}
void MessageExchanger::AutoSender::makePack(uint8_t *pack, float t, float h)
{
    // 1 + 1 + 1 + 4 + 4 + 1
    pack[0] = 0x40;
    pack[1] = 0x50;
    pack[2] = MessageExchanger::Command::AUTOSEND_DATA;
    memcpy(&pack[3], &t, sizeof(float));
    memcpy(&pack[7], &h, sizeof(float));
    uint8_t crc = MessageExchanger::getCrc(pack, 3, 11, MessageExchanger::Command::AUTOSEND_DATA);
    pack[11] = crc;
}
#pragma endregion

// void SenderMSG::makeAndSendMessage()
// {
    // float t = Temperature::calculateTemp();
    // float h = Humidity::calcHumidity();

    // TFT::printTempAndHumidity(t, h);

    // char temperature[12];
    // char humidity[12];
    // formatValue(temperature, sizeof(temperature), t);
    // formatValue(humidity, sizeof(humidity), h);
    // sendMessage(temperature, humidity);
// }

// void SenderMSG::sendMessage(char temperature[12], char humidity[12])
// {
//     char message[64];
//     snprintf(message, sizeof(message), "Temp %s °C | Humidity %s", temperature, humidity);
//     Serial.println(message);
// }

// void SenderMSG::formatValue(char *outBuf, size_t bufSize, float data)
// {
//     if (data <= -999.0f)
//     {
//         snprintf(outBuf, bufSize, "1000.0");
//     }
//     else
//     {
//         snprintf(outBuf, bufSize, "%.2f", data);
//     }
// }