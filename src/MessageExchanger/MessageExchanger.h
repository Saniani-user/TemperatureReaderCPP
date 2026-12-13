#pragma once

class MessageExchanger
{
    friend class InputCommand;
    friend class CommandExecuter;
    friend class SendData;
    friend class AutoSender;
    friend class IAMESP32;

    class SendData {
        public:
        static void sendPack(uint8_t* pack, int size);
    };

    class AutoSender{
        public:
        static void sendData(float t, float h);
        private:
        static void makePack(uint8_t *pack, float t, float h);
    };
    
public:
    static void checkAutoMessage();
    static void checkInputMessage();
    

private:
    static size_t printCounter;
    static const size_t MAX_PRINT_COUNT;
    static void makeAndSendMessage();
    static void sendMessage(char temperature[12], char humidity[12]);
    static void formatValue(char* outBuf, size_t bufSize, float data);
    static boolean checkCrc(const uint8_t* data, uint8_t size, uint8_t command, uint8_t inputCrc);
    static uint8_t getCrc(const uint8_t* data, int offset, int size, uint8_t command);
    static uint8_t shiftCrc(uint8_t crc);

    enum Command : uint8_t
    {
        AUTOSEND_DATA = 0x01,
        PING = 0x02,
        GET_STATUS = 0x03
    };
};