#pragma once

#include <esp_now.h>

#include "controlPacket.h"

bool isConnected;

void setupESPNOW();
void disableESPNOW();
void setupConnection();
void startConnection();
void sendPacket(controlPacket packet);
