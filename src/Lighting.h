#pragma once
#include "../wolf/wolf.h"
#include <cmath>

// Everything that depends on the time of day, computed once per frame
// and handed to whatever needs it (the floor, the city, the sky...).
struct Lighting
{
    glm::vec3 sunDir;      // unit vector pointing TOWARD the sun
    glm::vec3 sunColor;    // color AND strength of the sunlight (black at night)
    glm::vec3 ambient;     // the base light that reaches everything
    float     daylight;    // 0 = full night, 1 = full day
    float     windowLights; // 0..1 = fraction of the windows that have their light on
};

// timeOfDay goes from 0 to 1 and then starts again:
//   0.00 = sunrise (sun in the east)    0.25 = noon
//   0.50 = sunset  (sun in the west)    0.75 = midnight
inline Lighting computeLighting(float timeOfDay)
{
    Lighting l;

    // The sun travels along a circle: east (+X) -> up -> west (-X) -> under the floor.
    float angle = glm::radians(360.0f) * timeOfDay;
    // The sun rises behind the starting camera (+Z is "east"), passes over the city,
    // and sets in front of it (-Z is "west"). A small side tilt keeps noon from being exactly overhead.
    const float SUN_SIDE_TILT = 0.15f;
    l.sunDir = glm::normalize(glm::vec3(SUN_SIDE_TILT, std::sin(angle), std::cos(angle)));

    float height = l.sunDir.y;   // 1 = high in the sky, 0 = on the horizon, negative = night

    l.daylight = glm::clamp(height * 4.0f, 0.0f, 1.0f);

    // Window lights: some come on around sunset, then most go off as the night goes on,
    // and the last ones go off at sunrise.
    const float EVENING_LIGHTS  = 0.35f;   // fraction of the windows lit just after sunset
    const float LATE_NIGHT_KEEP = 0.20f;   // how much of that is still lit at midnight
    float turnOn  = glm::smoothstep(0.47f, 0.57f, timeOfDay);          // around sunset
    float turnOff = glm::smoothstep(0.55f, 0.78f, timeOfDay);          // towards midnight
    float dawn    = 1.0f - glm::smoothstep(0.93f, 0.99f, timeOfDay);   // towards sunrise
    l.windowLights = EVENING_LIGHTS * turnOn * (1.0f - (1.0f - LATE_NIGHT_KEEP) * turnOff) * dawn;

    // Low sun = orange, high sun = white
    float warm = glm::clamp(height * 2.5f, 0.0f, 1.0f);
    glm::vec3 sunOrange(1.0f, 0.45f, 0.15f);
    glm::vec3 sunWhite (1.0f, 0.95f, 0.85f);
    l.sunColor = glm::mix(sunOrange, sunWhite, warm) * 0.7f * l.daylight;

    // Night is dark blue, day is a soft gray
    l.ambient = glm::mix(glm::vec3(0.04f, 0.05f, 0.12f), glm::vec3(0.30f, 0.32f, 0.38f), l.daylight);

    return l;
}