#include "Temperature.h"
#include <Adafruit_SHT31.h>
#include "CommonData.h"
#include "Devices/SHT31/SHT31.h"

float Temperature::tempHistory [HISTORY_SIZE];
int Temperature::tempCount = 0;

void Temperature::readDataSHT31(){
  float t = SHT31::sht31.readTemperature();
  
  if(!isnan(t)){
    writeTempHistory(t);
  } else {
    Serial.println("Ошибка чтения SHT31");
    writeTempHistory(-1000.0f);
  }
}

void Temperature::initTempHistory()
{
    for (int i = 0; i < HISTORY_SIZE; i++)
    {
        tempHistory[i] = -1000.0f;
    }
}

void Temperature::writeTempHistory(float t)
{
    tempHistory[tempCount++] = t;
    tempCount = tempCount % HISTORY_SIZE;
}

float Temperature::calculateTemp()
{
    float temperature = 0;
    int naCounter = 0;

    for (int t = 0; t < HISTORY_SIZE; t++)
    {
        if (tempHistory[t] <= -999.0f)
        {
            naCounter++;
            continue;
        }
        temperature += tempHistory[t];
    }

    return getAverageTemp(naCounter, temperature);
}

float Temperature::getAverageTemp(int naCounter, float temperature)
{
    int n = HISTORY_SIZE - naCounter;
    if (n == 0)
    {
        return -1000.0f;
    }
    else
    {
        return temperature / n;
    }
}
