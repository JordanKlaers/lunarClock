#pragma once

#include <RTClib.h>


namespace TimeManager
{
    // Initialize RTC and internal state
    void initialize();

    // Called regularly from loop()
    void update();


    // Returns true if the RTC contains a valid time
    bool checkIsRtcValid();


    // Attempts to synchronize RTC from WiFi + NTP
    // Returns true if successful
    bool sync();


    // Returns the current RTC time
    DateTime now();
}