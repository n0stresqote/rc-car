#include <Arduino.h>
#include "getMAC.h"

#define LED_BUILTIN 2

#define JOY_X_PIN 34
#define JOY_Y_PIN 35

int rawX;
int rawY;

void setup() {
  Serial.begin(115200);
  // getAddress(); MAC Address getter
  
  pinMode(LED_BUILTIN, OUTPUT);


}

void loop() {
  rawX = analogRead(JOY_X_PIN);
  rawY = analogRead(JOY_Y_PIN);
  Serial.printf("X: %4d | Y: %4d   \r", rawX, rawY);
  delay(20); 
}