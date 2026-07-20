#pragma once

#define FRAME_WIDTH  240
#define FRAME_HEIGHT 240

#define FRAME_SIZE (FRAME_WIDTH * FRAME_HEIGHT * 2)

#define FRAME_COUNT 721

#define FRAME_DELAY_MS 5



namespace DisplayManager
{
    void initialize();

    void drawMoonFrame(const char* filename);

    void playMoonAnimation();
    void calculateMoonShadowMask(float illumination, bool waxing, float terminatorAngleDeg);
    void applyMoonShadow();
}