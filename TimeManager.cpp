#include "TimeManager.h"

#include <WiFi.h>
#include <WiFiManager.h>
#include <time.h>


namespace TimeManager {
  RTC_DS3231 rtc;
  WiFiManager wm;
  bool rtcAvailable = false;

  void initialize() {
    //ensure chip is available, and initialized
    rtcAvailable = rtc.begin();
    if (!rtcAvailable) {
      Serial.println("RTC not detected!");
      return;
    }
    //Check if chip has a valid time
    bool isRTCValid = TimeManager::checkIsRtcValid();
    if (!isRTCValid) {
      Serial.println("RTC does not have a valid date!");
      // connect to wifi to ensure the time is up to date and valid
      bool updateSuccessful = TimeManager::sync();
      if (!updateSuccessful) {
        Serial.println("Unable to update the RTC time!");
      } else {
        Serial.println("RTC time updated using wifi");
      }
    }
  }


  void update() {

  }


  // --------------------------------------------------
  // Check if RTC contains a trustworthy time
  // --------------------------------------------------
  bool checkIsRtcValid() {
    if (!rtcAvailable) {
      return false;
    }
    if (rtc.lostPower()) {
      return false;
    }
    DateTime now = rtc.now();
    // Reject obviously invalid default dates
    if (now.year() < 2024) {
      return false;
    }
    return true;
  }


  // --------------------------------------------------
  // Connect to saved WiFi credentials
  //--------------------------------------------------
  bool connectSavedWifi() {
    Serial.println("Attempting WiFi connection...");

    WiFi.mode(WIFI_STA);

    // This attempts stored credentials.
    // If they don't exist, it returns false.
    bool connected = wm.autoConnect();


    if (connected) {
      Serial.println("WiFi connected!");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("No saved WiFi credentials.");
    }


    return connected;
  }


  // --------------------------------------------------
  // Start AP setup portal and wait for credentials
  // --------------------------------------------------
  bool startConfigPortal() {
    Serial.println("Starting configuration portal...");
    WiFi.mode(WIFI_STA);
    bool connected = wm.startConfigPortal("MoonDisplaySetup");
    if (connected) {
      Serial.println("WiFi configured!");
    } else {
      Serial.println("Configuration failed.");
    }
    return connected;
  }


  // --------------------------------------------------
  // Get time from NTP and write RTC
  // --------------------------------------------------
  bool syncFromNtp() {
    Serial.println("Requesting NTP time...");

    configTime(
      0,  // UTC offset
      0,  // DST offset
      "pool.ntp.org");

    struct tm timeinfo;

    if (!getLocalTime(&timeinfo)) {
      Serial.println("NTP failed.");
      return false;
    }

    Serial.println("NTP time received:");
    Serial.println(&timeinfo, "%Y-%m-%d %H:%M:%S");

    rtc.adjust(DateTime(
      timeinfo.tm_year + 1900,
      timeinfo.tm_mon + 1,
      timeinfo.tm_mday,
      timeinfo.tm_hour,
      timeinfo.tm_min,
      timeinfo.tm_sec));

    Serial.println("RTC updated.");
    return true;
  }


  // --------------------------------------------------
  // Public sync function
  //
  // Flow:
  // 1. Try saved WiFi
  // 2. If unavailable, open AP
  // 3. Get NTP time
  // 4. Shutdown WiFi
  // --------------------------------------------------
  bool sync() {
    bool connected = false;
    connected = connectSavedWifi();
    if (!connected) {
      connected = startConfigPortal();
    }
    if (!connected) {
      Serial.println("Unable to connect.");
      return false;
    }
    bool success = syncFromNtp();
    // Turn WiFi completely off afterward.
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);

    return success;
  }


  // --------------------------------------------------
  // Return current RTC time
  // --------------------------------------------------
  DateTime now() {
    return rtc.now();
  }
}