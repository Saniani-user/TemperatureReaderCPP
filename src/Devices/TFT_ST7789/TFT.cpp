#include <Adafruit_ST7789.h>
#include "CommonData.h"
#include "Devices/TFT_ST7789/TFT.h"
Adafruit_ST7789 TFT::tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void TFT::initTFT()
{
    pinMode(TFT_BLK, OUTPUT);
    tft.init(240, 240, SPI_MODE3);
    digitalWrite(TFT_BLK, HIGH);
    tft.fillScreen(tft.color565(245, 100, 100));
    tft.setCursor(75, 108);
    tft.setTextColor(tft.color565(247,207,171));
    tft.setTextSize(3);
    tft.setRotation(1);
    tft.print("Hello");    
}

void TFT::printTempAndHumidity(const float temp, const float humidity){
    tft.fillRect(0,60, 240, 120, tft.color565(190, 20, 20)); // основной фон текста
    tft.fillRect(0, 50, 240, 10, tft.color565(247,207,171)); // полоса сверху
    tft.fillRect(0, 180, 240, 10, tft.color565(247,207,171)); // полоса снизу
    tft.setTextSize(2);
    printTemperature(temp);
    printHumidity(humidity);
    
}

void TFT::printTemperature(const float temp){
    tft.setCursor(10,82);
    tft.print("Temperature is: ");
    tft.setCursor(10,102);
    if(temp<=-100.0f){
        tft.print("Nan");
    }
    else
    {
        tft.print(temp, 2);
        paintTempIndicator(temp);
    }    
}

void TFT::printHumidity(const float humidity){
    tft.setCursor(10,122);
    tft.print("Humidity is: ");
    tft.setCursor(10,142);
    if(humidity<=-100.0f){
        tft.print("Nan");
    }
    else
    {
        tft.print(humidity, 2);
    }    
}

void TFT::printNonSensor(){
    tft.fillRect(0,80, 240, 80, tft.color565(255, 20, 20));
    tft.setCursor(10,110);
    // tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);
    tft.print("Sensor not found...");
}

void TFT::paintTempIndicator(const float temp)
{
    if (temp < 0 )
    {
        //всегда coldMin 
        printCircle(rColdMin, gColdMin, bColdMin);
    }
    else if (temp >= 0.0f && temp < 15.0f)
    {
        // coldMin -> coldMax
        CircleData circleData{.minTemp = 0.0f, .maxTemp = 15.0f, .temp = temp, .colorsMinMax = {{rColdMin, rColdMax}, {gColdMin, gColdMax}, {bColdMin, bColdMax}}};
        printCircle(circleData);
    }
    else if(temp >= 15.0f && temp <20.0f)
    {
        //coldMax->normal
        CircleData circleData{.minTemp = 15.0f, .maxTemp = 20.0f, .temp = temp, .colorsMinMax = {{rColdMax, rNormal}, {gColdMax, gNormal}, {bColdMax, bNormal}}};
        printCircle(circleData);
    }
    else if (temp>=20.f && temp<22.0f)
    {   
        // normal->normalHot
        CircleData circleData{.minTemp = 20.0f, .maxTemp = 22.0f, .temp = temp, .colorsMinMax = {{rNormal, rNormalHot}, {gNormal, gNormalHot}, {bNormal, bNormalHot}}};
        printCircle(circleData);
    }
    
    else if (temp >= 22.0f && temp < 25.0f){
        // normalHot->hotMin
        CircleData circleData{.minTemp = 22.0f, .maxTemp = 25.0f, .temp = temp, .colorsMinMax = {{rNormalHot, rHotMin}, {gNormalHot, gHotMin}, {bNormalHot, bHotMin}}};
        printCircle(circleData);
    }
    else if (temp >= 25.0f && temp < 40.0f)
    {
        // hotMin-HotMax
        CircleData circleData{.minTemp = 27.0f, .maxTemp = 40.0f, .temp = temp, .colorsMinMax = {{rHotMin, rHotMax}, {gHotMin, gHotMax}, {bHotMin, bHotMax}}};
        printCircle(circleData);
    }
    else{
        // всегда hotMax
        printCircle(rHotMax, gHotMax, bHotMax);
    }
}

void TFT::printCircle(const CircleData &circleData){

    float delta = getTemperatureProportion(circleData);
    int16_t color[3];
    for (int c = 0; c < 3; c++){
        color[c] = getColor(circleData.colorsMinMax[c][0], circleData.colorsMinMax[c][1], delta);
    }
    printCircle(color[0], color[1], color[2]);
}

void TFT::printCircle(int16_t r, int16_t g, int16_t b)
{
    tft.setCursor(76, 109);
    tft.fillCircle(78, 109, 6, tft.color565(r, g, b));
}

float TFT::getTemperatureProportion(const CircleData &circleData){
    
    float deltaMax = circleData.maxTemp - circleData.minTemp;
    float currentDelta = circleData.maxTemp - circleData.temp;
    return currentDelta / deltaMax;
    
}

int16_t TFT::getColor(int16_t min, int16_t max, float delta){
    float floatColor = max - ((max - min) * delta);
    return static_cast<int8_t> (std::lround(floatColor));
}