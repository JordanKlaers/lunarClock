#pragma once

namespace DisplayManager
{
    void initialize();

    void drawMoonFrame(const char* filename);

    void playMoonAnimation(
        const char* folder,
        int frameCount,
        int fps
    );

    void updateMoonAnimation();
}