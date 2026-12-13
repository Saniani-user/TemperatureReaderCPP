#pragma once
#include <Adafruit_ST7789.h>
#include <stdint.h>

struct CircleData{
    float minTemp;
    float maxTemp;
    float temp;
    int16_t colorsMinMax[3][2];
};

class TFT{
public:
    static void initTFT();
    static void printTempAndHumidity(const float temp, const float humidity);
    
    static void printNonSensor();

private:
    static Adafruit_ST7789 tft;

    static constexpr int16_t rColdMin = 78;
    static constexpr int16_t gColdMin = 125;
    static constexpr int16_t bColdMin = 191;

    static constexpr int16_t rColdMax = 128;
    static constexpr int16_t gColdMax = 224;
    static constexpr int16_t bColdMax = 187;

    static constexpr int16_t rNormal = 100;
    static constexpr int16_t gNormal = 220;
    static constexpr int16_t bNormal = 100;

    static constexpr int16_t rNormalHot = 185;
    static constexpr int16_t gNormalHot = 230;
    static constexpr int16_t bNormalHot = 80;

    static constexpr int16_t rHotMin = 255;
    static constexpr int16_t gHotMin = 194;
    static constexpr int16_t bHotMin = 10;

    static constexpr int16_t rHotMax = 255;
    static constexpr int16_t gHotMax = 80;
    static constexpr int16_t bHotMax = 80;    

    static void printTemp(const float temp);
    static void printHumidity(const float humidity);
    static void printTemperature(const float temp);
    static void paintTempIndicator(const float temp);
    static float getTemperatureProportion(const CircleData &circleData);
    static int16_t getColor(int16_t min, int16_t max, float delta);
    static void printCircle(const CircleData &circleData);
    static void printCircle(int16_t r, int16_t g, int16_t b);
};