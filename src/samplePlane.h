#pragma once
#include "../samplefw/Sample.h"
#include "FPSCamera.h"
#include "Plane.h"
#include "City.h"
#include "Lighting.h"
#include "Sky.h"
#include "Roads.h"

class SamplePlane : public Sample
{
public:
    SamplePlane(wolf::App* pApp)
        : Sample(pApp, "SamplePlane"), m_plane(140.0f, 70.0f)
    {
        init();
    }

    ~SamplePlane();

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    Roads m_roads;
    Plane        m_plane;
    City m_city;
    Sky m_sky;
    FPSCamera*   m_pCam = nullptr;
    bool         m_initialized = false;   // stops init() from running twice
    bool m_rWasDown = false;   // was R pressed last frame?
    float m_timeOfDay = 0.08f;   // 0..1, starts in the morning
    float m_dayLength = 60.0f;   // seconds for one full day
};