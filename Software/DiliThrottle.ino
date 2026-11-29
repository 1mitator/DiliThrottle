/*
    Name:       DiliThrottle.ino
    Created:	  2026-11-29
    Author:     Somogyi Imre
*/
#include <Wire.h>
#include "Config.h"

#include <Joystick.h>

Joystick_ Joystick(
  0x03, 
  JOYSTICK_TYPE_MULTI_AXIS, 
  32, //32 buttons
  0,
  false,
  false, 
  false, 
  false, 
  false, 
  false,
  false, 
  true, //throttle
  false,
  true, //brake 
  false);

//AS5600 
#include <AS5600.h>
AS5600 magnEncoder1;
AS5600 magnEncoder2;

DiliThrottleConfig config;

int lastPosition[8];

#include "DiliThrottleMiniBoard.h"

unsigned int lastMillis = 0;
bool allapot = false;

DiliThrottleMiniBoard boardFront(config.boardFrontAddr);
DiliThrottleMiniBoard boardThumb1(config.boardThumb1Addr);
DiliThrottleMiniBoard boardThumb2(config.boardThumb2Addr);

//======Select TCA channel
void tcaselect(uint8_t i)
{
	if (i > 7) return;
	Wire.beginTransmission(config.tcaAddress);
	Wire.write(1 << i);
	Wire.endTransmission();
}

void setup()
{
	Wire.begin();
  
  if (config.debugMode)
	  Serial.begin(115200);             // Define baud rate
	
  Joystick.begin();

  boardFront.setup();
  boardThumb1.setup();
  boardThumb2.setup();

  lastMillis = millis();
  for(int i = 6;i<=13;i++){
    pinMode(6, INPUT);
    //int j = i - 6;
    lastPosition[i-6] =digitalRead(i);
  }
	delay(500);
}

void loop()
{
	unsigned int currentMillis = millis();
  
  //update miniboard status
  boardFront.update(currentMillis, Joystick, 0);
  boardThumb1.update(currentMillis, Joystick, 8);
  boardThumb2.update(currentMillis, Joystick, 16);

  //update throttle status
	if ((currentMillis - lastMillis) >= 10) {

    tcaselect(0);
    Joystick.setThrottle(map(magnEncoder1.readAngle(), config.throttle_max_1, config.throttle_min_1, 0.0, 1023.0));
    if (config.debugMode){
      //prnt angle, helps to set correct values
      Serial.print("Right:");
      Serial.println(magnEncoder1.readAngle());
    }
    tcaselect(1);
    Joystick.setBrake(map(magnEncoder2.readAngle(), config.throttle_min_2, config.throttle_max_2, 0.0, 1023.0));
    if (config.debugMode){
      //prnt angle, helps to set correct values
      Serial.print("Left:");
      Serial.println(magnEncoder2.readAngle());
    }
    lastMillis = currentMillis;
   
  }
    //2 way switch
  for(int i = 6;i<=13;i++){
    int status =  digitalRead(i);
    if (lastPosition != status){
        Joystick.setButton(24+(i-6),status);
    }
  }

}
