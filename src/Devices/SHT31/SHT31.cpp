#include "CommonData.h"
#include "SHT31.h"
#include "Devices/TFT_ST7789/TFT.h"

Adafruit_SHT31 SHT31::sht31 = Adafruit_SHT31();

void SHT31::findAndConnectSHT31(){
  for (uint8_t addr = 0x44; addr <= 0x45; addr++)
  {
    if(beginTransmittion(addr)){
      return;
    }    
  }
  TFT::printNonSensor();
  infiniteWait();
}

boolean SHT31::beginTransmittion(uint8_t addr)
{
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.beginTransmission(addr);
  if (Wire.endTransmission() == 0)
  {
    return connectSHT31(addr);
  }
  else
  {
    Serial.println("Датчик SHT31 не найден по адресу ");
    Serial.println(addr, HEX);
    return false;
  }
}

boolean SHT31::connectSHT31(uint8_t addr)
{
  if (!sht31.begin(addr))
  {
    Serial.println("Датчик SHT31 не найден по адресу ");
    Serial.println(addr, HEX);

    return false;
  }
  else
  {
    Serial.print("Датчик SHT31 найден по адресу ");
    Serial.printf("0X%02X\n", addr);
    return true;
  }
}

void SHT31::infiniteWait()
{
    while(1) delay(100);
}

