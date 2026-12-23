//Library imports
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

//File imports
#include "connectionHandler.h"
#include "controlPacket.h"
#include "telemetryPacket.h"

//Variables
uint8_t receiverAddress[] = {0x58, 0x2A, 0xBD, 0x60, 0xB7, 0x00};
esp_now_peer_info_t peerInfo;
bool isConnected = false;
int8_t rssi;
int FAILSAFE_TIMEOUT_MS = 250;
volatile unsigned long lastPacketTime;

telemetryPacket incomingPacket;

void setupESPNOW(){
    WiFi.mode(WIFI_STA);
    esp_now_init();
    esp_now_register_recv_cb(onDataReceive);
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

void sendPacket(controlPacket outcomingPacket){
    if(isConnected) {esp_now_send(receiverAddress, (uint8_t*) &outcomingPacket, sizeof(outcomingPacket));}
}

void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len){
    if(len == sizeof(incomingData)){
        memcpy(&incomingPacket, incomingData, sizeof(incomingData));
        rssi = info->rx_ctrl->rssi;
        lastPacketTime = millis();
    }
}

telemetryPacket getLatestPacket(){
    return incomingPacket;
}

bool isSignalActive(){
    if (millis() - lastPacketTime < FAILSAFE_TIMEOUT_MS && lastPacketTime != 0){
        return true;
    }
    else{
        return false;
    }
}

int8_t getSignalStrength(){
    return rssi;
}

int8_t getSignalStrengthTranslated(){ //Translate dB signal values into 0-5 for user readability
    if (rssi > -50){return 5;}
    else if (rssi > -65){return 4;}
    else if (rssi > -75){return 3;}
    else if (rssi > -85){return 2;}
    else if (rssi > -95){return 1;}
    else{return 0;}
}