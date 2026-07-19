#include "DisplayManager.h"

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

#include <JPEGDEC.h>


namespace DisplayManager {
  int currentFrame = 1;

  const int totalFrames = 362;
  const int frameDelay = 33;

  unsigned long lastFrameTime = 0;

  #define TFT_CS 5
  #define TFT_DC 6
  #define TFT_RST -1

  #define SD_CS 11


  Adafruit_GC9A01A tft(
    TFT_CS,
    TFT_DC,
    TFT_RST);


  JPEGDEC jpeg;


  // --------------------------------------------------
  // JPEG draw callback
  // --------------------------------------------------
  int jpegDraw(
    JPEGDRAW* pDraw) {
    tft.drawRGBBitmap(
      pDraw->x,
      pDraw->y,
      pDraw->pPixels,
      pDraw->iWidth,
      pDraw->iHeight);

    return 1;
  }


  // --------------------------------------------------
  // Initialize display + SD
  // --------------------------------------------------
  void initialize() {
    Serial.println("Initializing display...");
    SPI.begin();
    tft.begin();

    tft.setRotation(0);

    tft.fillScreen(
      GC9A01A_BLACK);


    Serial.println("Initializing SD...");

    if (!SD.begin(SD_CS, SPI, 4000000)) {
      Serial.println(
        "SD initialization failed!");
      uint8_t cardType = SD.cardType();

      if (cardType == CARD_NONE) {
        Serial.println("No SD card detected");
      } else {
        Serial.print("SD card type: ");
        Serial.println(cardType);
      }

      return;
    } else {
      Serial.println(
        "SD initialized.");
    }


    Serial.println(
      "Display initialized");
  }


  // --------------------------------------------------
  // Draw one JPEG frame
  // --------------------------------------------------
  void drawMoonFrame(const char* filename) {
    Serial.print("Drawing ");
    Serial.println(filename);

    File file = SD.open(filename);

    if (!file) {
      Serial.println("Failed to open JPEG");
      return;
    }

    if (jpeg.open(file, jpegDraw)) {
      jpeg.decode(0, 0, 0);
      jpeg.close();
    } else {
      Serial.println("JPEG decode failed");
    }

    file.close();
  }

  void updateMoonAnimation()
  {
      unsigned long now = millis();

      if (now - lastFrameTime < frameDelay)
      {
          return;
      }

      lastFrameTime = now;


      char filename[64];

      sprintf(
          filename,
          "/moon/frame_%05d.jpg",
          currentFrame
      );


      drawMoonFrame(filename);


      currentFrame++;

      if (currentFrame > totalFrames)
      {
          currentFrame = 1;
      }
  }
  // --------------------------------------------------
  // Play animation
  // --------------------------------------------------
  void playMoonAnimation(
    const char* folder,
    int frameCount,
    int fps) {
    char filename[64];

    int delayTime =
      1000 / fps;


    for (int frame = 1;
        frame <= frameCount;
        frame++) {

      sprintf(
        filename,
        "%s/frame_%05d.jpg",
        folder,
        frame);


      drawMoonFrame(
        filename);


      delay(
        delayTime);
    }
  }
}