#include "SamplePlane.h"

void SamplePlane::init()
{
    if (m_initialized) return;   // the constructor calls init(), and SampleRunner might too
    m_initialized = true;

    m_plane.init();
    m_city.init();
    m_pCam = new OrbitCamera(m_pApp);
    m_pCam->focusOn(glm::vec3(-110.0f, 0.0f, -110.0f), glm::vec3(110.0f, 70.0f, 110.0f));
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

    m_plane.render(view, proj);
    m_city.render(view, proj);
}

SamplePlane::~SamplePlane()
{
    delete m_pCam;
}