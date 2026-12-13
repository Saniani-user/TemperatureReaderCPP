#pragma once
class InputCommand{
    friend class MessageExchanger;    

    private:
    static void checkInputAvailable();
    static void readData();
    static int readCommand();
    static void checkCommand(int command);
    static void runCommand(uint8_t command);
};
