#include <Arduino.h>
#include <WiFi.h>
#include "getMAC.h"

void getAddress() {
  WiFi.mode(WIFI_STA);
  delay(200);
  Serial.print("MAC adresa desky: ");
  Serial.println(WiFi.macAddress());
}