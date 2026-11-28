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
};

// timeOfDay goes from 0 to 1 and then starts again:
//   0.00 = sunrise (sun in the east)    0.25 = noon
//   0.50 = sunset  (sun in the west)    0.75 = midnight
inline Lighting computeLighting(float timeOfDay)
{
    Lighting l;

    // The sun travels along a circle: east (+X) -> up -> west (-X) -> under the floor.
    float angle = glm::radians(360.0f) * timeOfDay;
    l.sunDir = glm::normalize(glm::vec3(std::cos(angle), std::sin(angle), 0.3f));

    float height = l.sunDir.y;   // 1 = high in the sky, 0 = on the horizon, negative = night

    l.daylight = glm::clamp(height * 4.0f, 0.0f, 1.0f);

    // Low sun = orange, high sun = white
    float warm = glm::clamp(height * 2.5f, 0.0f, 1.0f);
    glm::vec3 sunOrange(1.0f, 0.45f, 0.15f);
    glm::vec3 sunWhite (1.0f, 0.95f, 0.85f);
    l.sunColor = glm::mix(sunOrange, sunWhite, warm) * 0.7f * l.daylight;

    // Night is dark blue, day is a soft gray
    l.ambient = glm::mix(glm::vec3(0.04f, 0.05f, 0.12f), glm::vec3(0.30f, 0.32f, 0.38f), l.daylight);

    return l;
}