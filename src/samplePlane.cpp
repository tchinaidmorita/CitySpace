#include "SamplePlane.h"

void SamplePlane::init()
{
    if (m_initialized) return;   // the constructor calls init(), and SampleRunner might too
    m_initialized = true;

    m_plane.init();
    m_roads.init();
    m_city.init();
    m_sky.init();
    m_pCam = new FPSCamera(m_pApp);
}

void SamplePlane::update(float dt)
{
    m_pCam->update(dt);
    
    // Keep the camera out of the buildings (it is a ball of this radius)
    const float CAMERA_RADIUS = 1.0f;
    m_pCam->setPosition(m_city.resolveCollision(m_pCam->getPosition(), CAMERA_RADIUS));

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

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_sky.render(view, proj, light);    // first: it is the background
    m_plane.render(view, proj, light);
    m_roads.render(view, proj, light);
    m_city.render(view, proj, light);
}

SamplePlane::~SamplePlane()
{
    delete m_pCam;
}