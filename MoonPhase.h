#pragma once

#include <stdint.h>
#include <RTClib.h>

struct MoonPhaseResult
{
    float illumination;        // 0.0 - 1.0
    float illuminationPercent; // 0.0 - 100.0
    float elongation;          // degrees
    float phaseAngle;          // degrees
    float terminatorAngle;
    bool waxing;
};


class MoonPhase
{
public:

    static MoonPhaseResult calculate(
        const DateTime& dateTime
    );


private:

    static double julianDate(
        const DateTime& dateTime
    );


    static double normalizeAngle(
        double degrees
    );
};