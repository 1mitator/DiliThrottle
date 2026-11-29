/*
    Name:       DiliThrottleMiniBoard.cpp
    Created:	  2026-11-29
    Author:     Somogyi Imre
*/

//#include "Arduino.h”
#include "DiliThrottleMiniBoard.h"
DiliThrottleMiniBoard::DiliThrottleMiniBoard(unsigned int  address) {
	_address = address;
  _read = 0x0;
  _change = 0;
  _counter = 0;
  _old_AB =  0;
  _new_AB = 0;
  _dir = 0; 
  _pcf = PCF8574(_address);
}

void DiliThrottleMiniBoard::setup(){
  _pcf.begin();
  _read = _pcf.read8();
  _lastMillis = millis();
}

void DiliThrottleMiniBoard::update(unsigned int time, Joystick_ joystick, unsigned int startButtonPosition){
	
  uint8_t new_read = _pcf.read8();
  if (new_read != _read){

    //encoder read
    _new_AB = ((new_read & 0b00100000)>>4) | ((new_read & 0b10000000)>>7);
    if (_new_AB != _old_AB)
    {
      if (_new_AB == 0b00){
        switch (_change)
        {
          case 0b1001:
              _counter++;
              _dir = -1;
              _lastMillis = time;
              joystick.pressButton(startButtonPosition+5);
              //Serial.print("Counter:");
              //Serial.println(_counter);
            break;
          case 0b0110:
            _counter--;
            _dir = 1;
            _lastMillis = time;
            joystick.pressButton(startButtonPosition+7);
            //Serial.print("Counter:");
            //Serial.println(_counter);
            break;
        }
        _old_AB = 0;
        _change = 0;
      } else {
      if (_new_AB != 0b11)
        {
          _change = (_old_AB << 2) | _new_AB;
          _old_AB = _new_AB;
        }
      }
    }

    //buttons read
    for ( int i = 0; i < 8; i++){
      if( (i != 5) && (i != 7) ) {
          if((_read & (0b1 << i)) != (new_read & ( 0b1 << i))){
            if ((new_read & ( 0b1 << i)) != 0){
              joystick.pressButton(startButtonPosition+i);
            }else{
              joystick.releaseButton(startButtonPosition+i);
            }
          }
      }
    }
    _read = new_read;
  }
      //encoder press stop
    if (_dir != 0){
      if (_lastMillis + 50 < time){
        switch (_dir){
          case -1:
            joystick.releaseButton(startButtonPosition+5);
            break;
          case 1:
            joystick.releaseButton(startButtonPosition+7);
            break;
        }
        _dir = 0;
      }
    }
} 
 