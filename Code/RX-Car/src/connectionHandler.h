    //Settings
    #pragma once

    //Library imports
    #include <esp_now.h>

    //File imports
    #include "controlPacket.h"
    #include "telemetryPacket.h"

    //Method definition
    void setupESPNOW();
    void disableESPNOW();
    void setupConnection();
    void startConnection();
    void endConnection();
    void sendPacket(telemetryPacket packet);
    void onDataReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len);
    controlPacket getLatestPacket();
    bool isSignalActive();
    int8_t getSignalStrength();
    int8_t getSignalStrengthTranslated();

