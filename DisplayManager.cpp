#include "DisplayManager.h"

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <math.h>
#include <stdint.h>
#include <JPEGDEC.h>

uint16_t frameBuffer[FRAME_WIDTH * FRAME_HEIGHT];
#define MOON_SIZE 240
uint8_t moonShadowMask[MOON_SIZE * MOON_SIZE];

// Replacement for GLSL smoothstep
float smoothstep(
  float edge0,
  float edge1,
  float x) {
  float t =
    constrain(
      (x - edge0) / (edge1 - edge0),
      0.0f,
      1.0f);

  return t * t * (3.0f - 2.0f * t);
}

namespace DisplayManager {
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
    SPI.begin();
    tft.begin();
    tft.setSPISpeed(80000000);

    tft.setRotation(0);

    tft.fillScreen(
      GC9A01A_BLACK);


    if (!SD.begin(SD_CS, SPI, 65000000)) {
      return;
    }
    // DisplayManager::calculateMoonShadowMask(PI / 4);
  }


  // --------------------------------------------------
  // Draw one JPEG frame
  // --------------------------------------------------
  void drawMoonFrame(const char* filename) {
    File file = SD.open(filename);

    if (!file) {
      return;
    }

    if (jpeg.open(file, jpegDraw)) {
      jpeg.setPixelType(RGB565_LITTLE_ENDIAN);
      jpeg.decode(0, 0, 0);
      jpeg.close();
    } else {
      Serial.println("JPEG decode failed");
    }

    file.close();
  }


  // --------------------------------------------------
  // Play animation
  // --------------------------------------------------
  void playMoonAnimation() {
    File moonFile = SD.open("/moon.bin");
    if (!moonFile) {
      return;
    }
    for (int frame = 0; frame < FRAME_COUNT; frame = frame + 1) {
      uint32_t offset =
        frame * FRAME_SIZE;
      moonFile.seek(offset);

      size_t bytesRead =
        moonFile.read(
          (uint8_t*)frameBuffer,
          FRAME_SIZE);

      if (bytesRead != FRAME_SIZE) {
        break;
      }
      DisplayManager::applyMoonShadow();
      tft.drawRGBBitmap(
        0,
        0,  
        frameBuffer,
        FRAME_WIDTH,
        FRAME_HEIGHT);
    }
    moonFile.close();
  }

  void calculateMoonShadowMask(float illumination, bool waxing, float terminatorAngleDeg)
{
    const float centerX = MOON_SIZE / 2.0f; // 120
    const float centerY = MOON_SIZE / 2.0f; // 120
    const float radius = MOON_SIZE / 2.0f;  // 120

    // Convert terminator angle to radians
    float terminatorAngleRad = terminatorAngleDeg * PI / 180.0f;

    // Blur width in pixels for smooth edge
    const float blurWidth = 15.0f;

    for (int y = 0; y < MOON_SIZE; y++)
    {
        for (int x = 0; x < MOON_SIZE; x++)
        {
            int index = y * MOON_SIZE + x;

            // Calculate distance from center
            float dx = x - centerX;
            float dy = y - centerY;
            float dist = sqrtf(dx * dx + dy * dy);

            // Check if outside the moon circle
            if (dist > radius)
            {
                moonShadowMask[index] = 0; // Outside moon, no shadow applied
                continue;
            }

            // Rotate coordinates by terminator angle
            float cosAngle = cosf(terminatorAngleRad);
            float sinAngle = sinf(terminatorAngleRad);
            float rx = dx * cosAngle - dy * sinAngle;
            float ry = dx * sinAngle + dy * cosAngle;

            // Normalize the rotated y-coordinate to [-1, 1]
            float ny = ry / radius;

            // Calculate terminator curve shape based on illumination
            // illumination = 0.0 (new moon) -> full shadow
            // illumination = 0.5 (half moon) -> straight vertical line
            // illumination = 1.0 (full moon) -> no shadow
            float phase = acosf(constrain(2.0f * illumination - 1.0f, -1.0f, 1.0f));
            float curvature = cosf(phase);

            // Calculate the x-position of the terminator at this y-coordinate
            // Using ellipse equation: the terminator curves based on illumination
            float heightFactor = sqrtf(max(0.0f, 1.0f - ny * ny));
            float terminatorX = curvature * heightFactor * radius;

            // Calculate signed distance from terminator
            // Positive = on lit side, Negative = on dark side
            float signedDistance;
            if (waxing)
            {
                // Waxing: right side is lit
                signedDistance = rx - terminatorX;
            }
            else
            {
                // Waning: left side is lit
                signedDistance = terminatorX - rx;
            }

            // Apply smooth transition using smoothstep for blur
            float alpha = smoothstep(-blurWidth, blurWidth, signedDistance);

            // Convert to shadow value
            // alpha = 1.0 -> lit (shadow = 0)
            // alpha = 0.0 -> dark (shadow = 255)
            moonShadowMask[index] = (uint8_t)((alpha) * 255.0f);
        }
    }
}
  void applyMoonShadow()
  {
    for (int i = 0; i < MOON_SIZE * MOON_SIZE; i++)
    {
        uint8_t shadow = moonShadowMask[i];

        // No shadow, don't touch the pixel
        if (shadow == 0)
            continue;


        uint16_t pixel = frameBuffer[i];


        // Extract RGB565 components
        uint8_t r = (pixel >> 11) & 0x1F;
        uint8_t g = (pixel >> 5) & 0x3F;
        uint8_t b = pixel & 0x1F;


        // Darken pixel
        r = (r * (255 - shadow)) / 255;
        g = (g * (255 - shadow)) / 255;
        b = (b * (255 - shadow)) / 255;


        // Repack RGB565
        frameBuffer[i] =
            (r << 11) |
            (g << 5) |
            b;
    }
  }
}