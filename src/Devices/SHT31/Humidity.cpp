#include <Arduino.h>
#include <Adafruit_SHT31.h>
#include "CommonData.h"
#include "Humidity.h"
#include "Devices/SHT31/SHT31.h"

float Humidity::humHistory[HISTORY_SIZE] = {0};
int Humidity::humCount = 0;

void Humidity::initHumHistory()
{
    for (int i = 0; i < HISTORY_SIZE; i++)
    {
        humHistory[i] = -1000.0f;
    }
}

void Humidity::readDataSHT31()
{
    float h = SHT31::sht31.readHumidity();
    // Serial.printf("Readed humidity %.2f", h);
    if (isnan(h))
    {   
        Humidity::writeHumHistory(-1000.0f);
    }
    else
    {
        Humidity::writeHumHistory(h);
    }    
}

void Humidity::writeHumHistory(float h)
{
    humHistory[humCount++] = h;
    humCount = humCount % HISTORY_SIZE;
}

float Humidity::calcHumidity()
{
    int counter = 0;
    float humidity = 0.0f;
    for(int i = 0; i<HISTORY_SIZE; i++){
        if(humHistory[i]>-75.0f)
        {
            counter ++;
            humidity += humHistory[i];
        }
    }
    return getAverageHumidity(humidity, counter);
}

float Humidity::getAverageHumidity(float h, int counter)
{
    if(counter>0)
    {
        return h/counter;
    }
    else
    {
        return - 1000.0f;
    }
}
