#pragma once
#include "../samplefw/Sample.h"
#include "../samplefw/OrbitCamera.h"
#include "Plane.h"
#include "City.h"

class SamplePlane : public Sample
{
public:
    SamplePlane(wolf::App* pApp)
        : Sample(pApp, "SamplePlane"), m_plane(120.0f, 60.0f)
    {
        init();
    }

    ~SamplePlane();

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    Plane        m_plane;
    City m_city;
    OrbitCamera* m_pCam = nullptr;
    bool         m_initialized = false;   // stops init() from running twice
    bool m_rWasDown = false;   // was R pressed last frame?
};