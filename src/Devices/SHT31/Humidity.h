#pragma once
#include "CommonData.h"

 class Humidity{
    public:
    static void initHumHistory();
    static void readDataSHT31();    
    static float calcHumidity();
    

private:
    static int humCount;
    static float humHistory[HISTORY_SIZE];
    static void writeHumHistory(float h);
    static float getAverageHumidity(float h, int counter);
 };