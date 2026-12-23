//Library imports
#include <Arduino.h>

//FIle imports
#include "getMAC.h"
#include "pins.h"

void hardwareSetup();

void setup() {
  Serial.begin(115200);
  hardwareSetup();
}

void loop() {

}

void hardwareSetup(){
  pinMode(LED_BUILTIN, OUTPUT);
}