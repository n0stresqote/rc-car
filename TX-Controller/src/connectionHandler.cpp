//Library imports
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

//File imports
#include "connectionHandler.h"
#include "controlPacket.h"

//Variables
uint8_t receiverAddress[] = {0x58, 0x2A, 0xBD, 0x60, 0xB7, 0x00};
esp_now_peer_info_t peerInfo;
bool isConnected = false;

void setupESPNOW(){
    WiFi.mode(WIFI_STA);
    esp_now_init();
}

void disableESPNOW(){
    endConnection();
    esp_now_deinit();
    WiFi.mode(WIFI_OFF);
}

void setupConnection(){
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
}

void startConnection(){
    esp_now_add_peer(&peerInfo);
    isConnected = true;
}

void endConnection(){
    isConnected = false;
    esp_now_del_peer(receiverAddress);
}

void sendPacket(controlPacket packet){
    if(isConnected) {esp_now_send(receiverAddress, (uint8_t*) &packet, sizeof(packet));}
}