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
  controlPacket outcomingPacket; //Outcoming packet init
  
  //Hardware reading
  joystickValues jsValues = readJoysticks();
  Serial.printf("X: %5d | Y: %5d\r", jsValues.x, jsValues.y);

  //Outcoming packet assembly
  outcomingPacket.x = jsValues.x;
  outcomingPacket.y = jsValues.y;
  sendPacket(outcomingPacket);

  isSignalActive(); //TODO: Connection loss warn: LED/Buzzer, display
  //TODO: implement telemtry displaying

  //Telemetry packet processing
  telemetryPacket incomingPacket = getLatestPacket();
  float batteryVoltage = incomingPacket.batteryVoltage;

  Serial.printf("Signal strength: %1d\r", getSignalStrengthTranslated());
  Serial.printf("Battery voltage: %.2f\r", batteryVoltage);
  delay(10);
}

void hardwareSettings(){
  pinMode(LED_BUILTIN, OUTPUT);
}