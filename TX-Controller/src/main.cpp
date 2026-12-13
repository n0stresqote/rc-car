#include <Arduino.h>
#include "getMAC.h"
#include "joystickController.h"

#define LED_BUILTIN 2

#define JOY_X_PIN 34
#define JOY_Y_PIN 35

void hardwareSettings();

void setup(){
  Serial.begin(115200);
  calibrateJoysticks();
  getAddress();
  hardwareSettings();
}

void loop(){
  joystickValues jsValues = readJoysticks();
  Serial.printf("X: %5d | Y: %5d\r", jsValues.x, jsValues.y);
  delay(20);
}

void hardwareSettings(){
  pinMode(LED_BUILTIN, OUTPUT);
}