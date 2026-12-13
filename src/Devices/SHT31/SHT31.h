#pragma once
#include <Adafruit_SHT31.h>
class SHT31{
    public:    
    static Adafruit_SHT31 sht31;
    static void findAndConnectSHT31();

    private:
    static boolean beginTransmittion(uint8_t addr);
    static boolean connectSHT31(uint8_t addr);
    static void infiniteWait();
};