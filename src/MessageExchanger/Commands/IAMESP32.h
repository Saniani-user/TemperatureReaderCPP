#pragma once
#include <cstdint>

class IAMESP32
{
public:
    static void run();
private:
    static int readCrc();
    static void getPack(uint8_t* pack);
};