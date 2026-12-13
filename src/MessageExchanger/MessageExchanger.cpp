#include <Arduino.h>
#include "MessageExchanger/MessageExchanger.h"
#include "Devices/SHT31/Temperature.h"
#include "Devices/SHT31/Humidity.h"
#include "Devices/TFT_ST7789/TFT.h"

size_t MessageExchanger::printCounter = 0;
const size_t MessageExchanger::MAX_PRINT_COUNT = 5;

void MessageExchanger::checkInputMessage()
{
    InputCommand::checkInputAvailable();
}

class InputCommand
{
public:
    static void checkInputAvailable()
    {
        if (Serial.available() < 1)
        {
            return;
        }

        readData();
    }

    static void readData()
    {   int command = -1;
        unsigned long deadline = millis() + 25;
        while (millis() < deadline)
        {
            if (Serial.read() == 0x40)
            {
                if (Serial.read() == 0x50)
                {
                    int command = readCommand();
                    break;
                }
            }
            delay(1);
        }
        checkCommand(command);
    }

    static int readCommand()
    {
        unsigned long deadline = millis() + 20;
        while (millis() < deadline)
        {
            if(Serial.available()<1)
            {
                delay(1);
                continue;
            }
            return Serial.read();
            
        }
        return -1;
    }

    

    static void checkCommand(int command){
        if(command != -1){
            runCommand(static_cast<uint8_t>(command));
        }
    }

    static void runCommand(uint8_t command)
    {
        switch(command){
            case 0x11:{
                CommandExecuter::IAMESP32::run();
                break;
            }
        }
    }
};

class CommandExecuter
{   public:
    static boolean checkCrc(uint8_t crc, uint8_t inputCrc)
    {
        if(crc == inputCrc)
        {
            return true;
        }
        else
        {
            return false;
        }
    }   

    class IAMESP32
    {
        public:

        static void run(){
            int inputCrc = readCrc();
            if(inputCrc == -1) 
            {
                return;
            }

            uint8_t crc = MessageExchanger::getCrc(nullptr, 0, 0, 0x11);
            if(!checkCrc(crc, static_cast<uint8_t>(inputCrc))){
                return;
            }

            uint8_t pack[4];
            getPack(pack);
            SendData::sendPack(pack, 4);
        }

        static int readCrc(){
            int inputCrc = -1;
            unsigned long deadline = millis() + 20;
           
            while(millis()<deadline)
            {
                if(Serial.available()==0)
                {
                    delay(1);
                    continue;
                }

                inputCrc = Serial.read();
                if (inputCrc != -1){
                    break;
                }
            }

            return inputCrc;          
        }

        

        static void getPack(uint8_t* pack){
            pack[0] = 0x40;
            pack[1] = 0x50;
            pack[2] = 0x11;
            pack[3] = MessageExchanger::getCrc(nullptr, 0, 0, 0x11);
        }        
    };
};

class SendData
{
    public:
    static void sendPack(uint8_t* pack, int size){
            Serial.write(pack, size);
        }
};

uint8_t MessageExchanger::getCrc(const uint8_t *data, int offset, int size, uint8_t command)
{
    uint8_t crc = 0x00;
    crc ^= command;
    crc = shiftCrc(crc);
    if(data == nullptr){
        return crc;
    }
    for (int i = offset; i< size; i ++)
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

class AutoSender {
    public:
    static void sendData(float t, float h){
        uint8_t pack [12];
        makePack(pack, t, h);
        Serial.write(pack, 12);

    }
    static void makePack(uint8_t *pack, float t, float h){
        //1 + 1 + 1 + 4 + 4 + 1
        pack[0] = 0x40;
        pack[1] = 0x50;
        pack[2] = MessageExchanger::Command::AUTOSEND_DATA;
        memcpy(&pack[3], &t, sizeof(float));
        memcpy(&pack[7], &h, sizeof(float));
        uint8_t crc = MessageExchanger::getCrc(pack, 3, 11, MessageExchanger::Command::AUTOSEND_DATA);
        pack[11] = crc;
    }
};

void MessageExchanger::checkMessage()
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