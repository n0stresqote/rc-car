//Lib imports
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

//File imports
#include "getMAC.h"
#include "joystickController.h"
#include "connectionHandler.h"
#include "pins.h" 
#include "controlPacket.h"


//Method definitions
void hardwareSettings();

void setup(){
  Serial.begin(115200);
  hardwareSettings();
  calibrateJoysticks();

  setupESPNOW();
  setupConnection();
  startConnection();
}

void loop(){
  joystickValues jsValues = readJoysticks();
  controlPacket outcomingPacket;
  outcomingPacket.x = jsValues.x;
  outcomingPacket.y = jsValues.y;

  Serial.printf("X: %5d | Y: %5d\r", jsValues.x, jsValues.y);
  sendPacket(outcomingPacket);
  isSignalActive(); //TODO: Connection loss warn: LED/Buzzer, display
  //TODO: implement telemtry displaying
}

void hardwareSettings(){
  pinMode(LED_BUILTIN, OUTPUT);
}