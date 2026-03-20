#ifndef IO_MANAGER_H
#define IO_MANAGER_H

#include <Arduino.h>
#include "Config.h"

class IOManager {
public:
    static void begin();
    static float readVoltage(int pin);
    static void digitalWrite(int pin, bool state);
    static bool digitalRead(int pin);
};

#endif
