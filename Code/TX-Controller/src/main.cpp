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
#include "telemetryPacket.h"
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

  //Outcoming packet assembly
  outcomingPacket.x = jsValues.x;
  outcomingPacket.y = jsValues.y;
  sendPacket(outcomingPacket);

  isSignalActive(); //TODO: Connection loss warn: LED/Buzzer, display
  //TODO: implement telemtry displaying

  //Telemetry packet processing
  telemetryPacket incomingPacket = getLatestPacket();
  float batteryVoltage = incomingPacket.batteryVoltage;

  //Debug printing
  Serial.printf("Joystick X: %5d | Joystick Y: %5d | Signal strength: %d | Battery Voltage: %.2fV   \r", jsValues.x, jsValues.y, getSignalStrengthTranslated(), batteryVoltage);

  delay(10);
}

void hardwareSettings(){
  pinMode(LED_BUILTIN, OUTPUT);
}