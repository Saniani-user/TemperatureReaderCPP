#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SHT31.h>

#include "Devices/SHT31/SHT31.h"
#include "Devices/SHT31/Temperature.h"
#include "Devices/SHT31/Humidity.h"
#include "MessageExchanger/MessageExchanger.h"
#include "Devices/TFT_ST7789/TFT.h"

int printCounter = 0;
const int MAX_PRINT_COUNT = 5;

void setup() {
  Serial.begin(9600); 
  delay(100);
  TFT::initTFT();
  delay(10);
  SHT31::findAndConnectSHT31();  
  Temperature::initTempHistory();
  Humidity::initHumHistory();
}



void checkInputMessage(){
  if(Serial.available()>0){
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if(cmd == "WHO_ARE_YOU") {
      Serial.println("I'AM_ESP32\n");
    }    
  }
}

void loop() {
  MessageExchanger::checkInputMessage();
  Temperature::readDataSHT31();
  Humidity::readDataSHT31();
  MessageExchanger::checkAutoMessage();
  delay(1000);
}