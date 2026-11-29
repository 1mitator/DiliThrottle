/*
    Name:       DiliThrottleMiniBoard.h
    Created:	  2026-11-29
    Author:     Somogyi Imre
*/

#ifndef DiliThrottleMiniBoard_h
#define DiliThrottleMiniBoard_h
//#include "Arduino.h" 
#include <PCF8574.h>
#include <Joystick.h>
class DiliThrottleMiniBoard {
public:
	DiliThrottleMiniBoard(unsigned int  address);
  void setup();
  void update(unsigned int time, Joystick_ joystick, unsigned int startButtonPosition);
private:
	unsigned int _address;
  uint8_t _read;

  volatile int _counter;
  uint8_t _old_AB; 
  uint8_t _new_AB;
  uint8_t _change;

  unsigned int _lastMillis;
  
  int _dir;

  PCF8574 _pcf;
};
#endif