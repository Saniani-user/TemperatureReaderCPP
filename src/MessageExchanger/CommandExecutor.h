#pragma once
#include <cstdint>
#include <Arduino.h>

class CommandExecutor{
    public:
    static boolean checkCrc(uint8_t crc, uint8_t inputCrc);
};