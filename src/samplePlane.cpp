#include "SamplePlane.h"

void SamplePlane::init()
{
    if (m_initialized) return;   // the constructor calls init(), and SampleRunner might too
    m_initialized = true;

    m_plane.init();
    m_city.init();
    m_pCam = new FPSCamera(m_pApp);
}

void SamplePlane::update(float dt)
{
    m_pCam->update(dt);

    bool rDown = m_pApp->isKeyDown('R');
    if (rDown && !m_rWasDown)      // R just went down this frame
        m_city.generate();
    m_rWasDown = rDown;
    
    float speed = m_pApp->isKeyDown('T') ? 8.0f : 1.0f;   // hold T to fast-forward
    m_timeOfDay += speed * dt / m_dayLength;
    if (m_timeOfDay >= 1.0f) m_timeOfDay -= 1.0f;
}

void SamplePlane::render(int width, int height)
{
    glm::mat4 view = m_pCam->getViewMatrix();
    glm::mat4 proj = m_pCam->getProjMatrix(width, height);
    
    Lighting light = computeLighting(m_timeOfDay);

    // for now the sky just fades between day blue and night dark
    glm::vec3 sky = glm::mix(glm::vec3(0.02f, 0.03f, 0.08f), glm::vec3(0.5f, 0.7f, 0.9f), light.daylight);
    glClearColor(sky.r, sky.g, sky.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_plane.render(view, proj, light);
    m_city.render(view, proj, light);
}

SamplePlane::~SamplePlane()
{
    delete m_pCam;
}