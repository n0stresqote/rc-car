//Lib imports
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

//File imports
#include "getMAC.h"
#include "connectionHandler.h"
#include "pins.h" 
#include "controlPacket.h"
#include "telemetryPacket.h"


//Method definitions
void hardwareSettings();

void setup(){
  Serial.begin(115200);
  hardwareSettings();

  setupESPNOW();
  setupConnection();
  startConnection();
}

void loop(){
  telemetryPacket outcomingPacket; //Outcoming packet init
  
  //Hardware reading
  
  //Outcoming packet assembly
  outcomingPacket.batteryVoltage = 7.4; //Test value; TODO: Implement LiPo battery voltage reading

  sendPacket(outcomingPacket);

  isSignalActive(); //TODO: Connection loss warn: LED/Buzzer, display
  //TODO: implement telemtry displaying

  //Control packet processing
  controlPacket incomingPacket = getLatestPacket();
  int x = incomingPacket.x;
  int y = incomingPacket.y;

  //Debug printing
  //Serial.printf("X: %5d | Y: %5d | Sig: %d | Bat: %.2fV   \r", jsValues.x, jsValues.y, getSignalStrengthTranslated(), batteryVoltage);

  delay(10);
}

void hardwareSettings(){
  pinMode(LED_BUILTIN, OUTPUT);
}