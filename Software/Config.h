/*
    Name:       Config.h
    Created:	  08.09.2025
    Author:     Somogyi Imre
*/

#ifndef Config_h
#define Config_h

#include <Arduino.h>

struct DiliThrottleConfig {
    uint8_t tcaAddress = 0x70;
    
    // Throttle calibration - SET debugMode True, and copy the values from the Serial Monitor
    bool debugMode = false;
    float throttle_min_1 = 3160.0; //right min
    float throttle_max_1 = 3855.0; //right max
    float throttle_min_2 = 1084.0; //left min
    float throttle_max_2 = 1756.0; //left max

    // Board addresses - ACCORDING THE SOLDERED JUMPER
    /*
        Soldering the jumper set address
        J3  J2  J1	PCF8574 address
        0	0	0	0x20
        0	0	1	0x21
        0	1	0	0x22
        0	1	1	0x23
        1	0	0	0x24
        1	0	1	0x25
        1	1	0	0x26
        1	1	1	0x27
    */
    unsigned int boardFrontAddr = 0x21;
    unsigned int boardThumb1Addr = 0x20; 
    unsigned int boardThumb2Addr = 0x24;
};

#endif
