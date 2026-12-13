#include "CommandExecutor.h"

boolean CommandExecutor::checkCrc(uint8_t crc, uint8_t inputCrc)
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