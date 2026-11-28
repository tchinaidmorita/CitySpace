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
}

void SamplePlane::render(int width, int height)
{
    glClearColor(0.5f, 0.7f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 view = m_pCam->getViewMatrix();
    glm::mat4 proj = m_pCam->getProjMatrix(width, height);
    glm::vec3 lightDir = glm::normalize(glm::vec3(0.5f, 0.8f, 0.3f));   // direction TOWARD the sun

    m_plane.render(view, proj, lightDir);
    m_city.render(view, proj, lightDir);
}

SamplePlane::~SamplePlane()
{
    delete m_pCam;
}