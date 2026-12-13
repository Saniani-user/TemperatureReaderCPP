#include <Arduino.h>
#include "IAMESP32.h"
#include "MessageExchanger/MessageExchanger.h"
#include "MessageExchanger/CommandExecutor.h"

void IAMESP32::run(){
            int inputCrc = readCrc();
            if(inputCrc == -1) 
            {
                return;
            }

            uint8_t crc = MessageExchanger::getCrc(nullptr, 0, 0, 0x11);
            if(!CommandExecutor::checkCrc(crc, static_cast<uint8_t>(inputCrc))){
                return;
            }

            uint8_t pack[4];
            getPack(pack);
            MessageExchanger::SendData::sendPack(pack, 4);
        }

        int IAMESP32::readCrc(){
            int inputCrc = -1;
            unsigned long deadline = millis() + 20;
           
            while(millis()<deadline)
            {
                if(Serial.available()==0)
                {
                    delay(1);
                    continue;
                }

                inputCrc = Serial.read();
                if (inputCrc != -1){
                    break;
                }
            }

            return inputCrc;          
        }

        

        void IAMESP32::getPack(uint8_t* pack){
            pack[0] = 0x40;
            pack[1] = 0x50;
            pack[2] = 0x11;
            pack[3] = MessageExchanger::getCrc(nullptr, 0, 0, 0x11);
        }  