#pragma once
#include "CommonData.h"

class Temperature{
    public:
    static void readDataSHT31();
    static void initTempHistory();
    static void writeTempHistory(float t);
    static float calculateTemp();    

    private:
    static int tempCount;
    static float tempHistory [HISTORY_SIZE];
    static float getAverageTemp(int naCounter, float temperature);
};