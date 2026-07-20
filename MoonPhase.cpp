#include "MoonPhase.h"
#include <math.h>
#include <RTClib.h>

static constexpr double MOON_DEGREE_TO_RADIAN = M_PI / 180.0;
static constexpr double MOON_RADIAN_TO_DEGREE = 180.0 / M_PI;



double MoonPhase::normalizeAngle(double degrees)
{
    degrees = fmod(degrees, 360.0);

    if (degrees < 0)
        degrees += 360.0;

    return degrees;
}



double MoonPhase::julianDate(const DateTime& dt)
{
    int y = dt.year();
    int m = dt.month();

    if (m <= 2)
    {
        y--;
        m += 12;
    }


    int A = y / 100;
    int B = 2 - A + A / 4;


    double jd =
        floor(365.25 * (y + 4716)) +
        floor(30.6001 * (m + 1)) +
        dt.day() +
        B -
        1524.5;


    double dayFraction =
        (
            dt.hour() +
            dt.minute() / 60.0 +
            dt.second() / 3600.0
        ) / 24.0;


    return jd + dayFraction;
}



MoonPhaseResult MoonPhase::calculate(
    const DateTime& dateTime
)
{
    MoonPhaseResult result{};


    double jd = julianDate(dateTime);


    // Days since J2000.0
    double d = jd - 2451545.0;



    //
    // Sun longitude
    //

    double Ms = normalizeAngle(
        357.5291 +
        0.98560028 * d
    );


    double sunLongitude = normalizeAngle(
        280.46646 +
        0.98564736 * d +
        1.9148 * sin(Ms * MOON_DEGREE_TO_RADIAN) +
        0.0200 * sin(2 * Ms * MOON_DEGREE_TO_RADIAN)
    );



    //
    // Moon longitude
    //

    double Lm = normalizeAngle(
        218.316 +
        13.176396 * d
    );


    double Mm = normalizeAngle(
        134.963 +
        13.064993 * d
    );


    double D = normalizeAngle(
        297.850 +
        12.190749 * d
    );


    double moonLongitude = Lm;


    moonLongitude +=
        6.289 *
        sin(Mm * MOON_DEGREE_TO_RADIAN);


    moonLongitude +=
        1.274 *
        sin((2 * D - Mm) * MOON_DEGREE_TO_RADIAN);


    moonLongitude +=
        0.658 *
        sin(2 * D * MOON_DEGREE_TO_RADIAN);


    moonLongitude +=
        0.214 *
        sin(2 * Mm * MOON_DEGREE_TO_RADIAN);


    moonLongitude -=
        0.186 *
        sin(Ms * MOON_DEGREE_TO_RADIAN);


    moonLongitude =
        normalizeAngle(moonLongitude);



    //
    // Elongation
    //

    double elongation =
        normalizeAngle(
            moonLongitude - sunLongitude
        );



    //
    // Illumination
    //

    double illumination =
        0.5 *
        (1.0 - cos(elongation * MOON_DEGREE_TO_RADIAN));

    double visualAngle = elongation * DEG_TO_RAD;
    if (elongation > 180.0)
    {
        result.elongation = 360.0 - elongation;
    }
    else
    {
        result.elongation = elongation;
    }
    result.waxing =
        elongation < 180.0;
    
    if (!result.waxing)
    {
        visualAngle = -visualAngle;
    }

    result.terminatorAngle = visualAngle;

    result.illumination =
        illumination;


    result.illuminationPercent =
        illumination * 100.0;


    result.phaseAngle =
        acos(
            2.0 * illumination - 1.0
        )
        * MOON_RADIAN_TO_DEGREE;


    


    return result;
}