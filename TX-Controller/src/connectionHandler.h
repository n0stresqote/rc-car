//Settings
#pragma once

//Library imports
#include <esp_now.h>

//File imports
#include "controlPacket.h"

//Variable definition
int FAILSAFE_TIMEOUT_MS = 250;
volatile unsigned long lastPacketTime;

//Method definition
void setupESPNOW();
void disableESPNOW();
void setupConnection();
void startConnection();
void sendPacket(controlPacket packet);
void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len);
bool isSignalActive();
