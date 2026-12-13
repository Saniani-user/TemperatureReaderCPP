#include <Arduino.h>
#include "InputCommand.h"
#include "Commands/IAMESP32.h"

void InputCommand::checkInputAvailable()
    {
        if (Serial.available() < 1)
        {
            return;
        }

        readData();
    }

    void InputCommand::readData()
    {   int command = -1;
        unsigned long deadline = millis() + 25;
        while (millis() < deadline)
        {
            if (Serial.read() == 0x40)
            {
                if (Serial.read() == 0x50)
                {
                    command = readCommand();
                    break;
                }
            }
            delay(1);
        }
        checkCommand(command);
    }

    int InputCommand::readCommand()
    {
        unsigned long deadline = millis() + 20;
        while (millis() < deadline)
        {
            if(Serial.available()<1)
            {
                delay(1);
                continue;
            }
            return Serial.read();
            
        }
        return -1;
    }

    

    void InputCommand::checkCommand(int command){
        if(command != -1){
            runCommand(static_cast<uint8_t>(command));
        }
    }

    void InputCommand::runCommand(uint8_t command)
    {
        switch(command){
            case 0x11:{
                IAMESP32::run();
                break;
            }
        }
    }