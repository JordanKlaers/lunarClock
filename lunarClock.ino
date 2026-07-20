#include "TimeManager.h"
#include "DisplayManager.h"
#include "MoonPhase.h"

void setup()
{
  Serial.begin(115200);
  delay(2000);

  Serial.println("Booting...");
  TimeManager::initialize();
  Serial.println("post initialize");
  DateTime current = TimeManager::now();
  Serial.println(current.timestamp());
  DisplayManager::initialize();

  

  MoonPhaseResult moon =
      MoonPhase::calculate(current);

  Serial.printf(
      "Moon illumination %.2f%\n",
      moon.illumination
  );
  Serial.printf(
      "Moon illuminationPercent %.2f%\n",
      moon.illuminationPercent
  );
  Serial.printf(
      "Moon elongation %.2f%\n",
      moon.elongation
  );
  Serial.printf(
      "Moon phaseAngle %.2f%\n",
      moon.phaseAngle
  );
  Serial.printf(
      "Moon terminatorAngle %.2f%\n",
      moon.terminatorAngle
  );
  Serial.printf(
    "Moon waxing %d\n",
    moon.waxing
);

  DisplayManager::calculateMoonShadowMask(
    moon.illumination,
    moon.waxing,
    moon.terminatorAngle
  );
  // DisplayManager::calculateMoonShadowMask(moon.terminatorAngle);
}

void loop()
{
    DisplayManager::playMoonAnimation();
}

/*
#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_GC9A01A.h"
#include <WiFiManager.h>
#include <time.h>
#include <WiFi.h>
WiFiManager wm;
#define TFT_DC  6
#define TFT_CS 5
/*
DS3231
-------
VIN  ------------ 3V
GND  ------------ GND
SDA  ------------ SDA
SCL  ------------ SCL


Round TFT
---------
VIN   ----------- 3V
GND   ----------- GND
SCK   ----------- SCK
MOSI  ----------- MO
MISO  ----------- not connected (optional)
TFTCS ----------- GPIO 5
DC    ----------- GPIO 6
RST   ----------- not connected
LITE  ----------- 3V 
SDCS  ----------- GPIO 11 


void setup() {
  WiFi.mode(WIFI_STA); // explicitly set mode, esp defaults to STA+AP    
    // put your setup code here, to run once:
    Serial.begin(115200);
    
    //reset settings - wipe credentials for testing
    //wm.resetSettings();

    wm.setConfigPortalBlocking(false);
    // wm.setConfigPortalTimeout(60);
    //automatically connect using saved credentials if they exist
    //If connection fails it starts an access point with the specified name
    if(wm.autoConnect("AutoConnectAP")){
        Serial.println("connected...yeey :)");
    }
    else {
        Serial.println("Configportal running");
    }
  // put your setup code here, to run once:
  // tft.begin();

}

void loop() {
  wm.process();
  // put your main code here, to run repeatedly:

}
*/