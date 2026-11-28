#include "FPSCamera.h"
#include <cmath>

FPSCamera::FPSCamera(wolf::App* pApp)
    : m_pApp(pApp)
{
    _captureMouse(true);
}

// Hides the cursor and lets it move forever (needed for mouse look).
void FPSCamera::_captureMouse(bool capture)
{
    glfwSetInputMode(m_pApp->getWindow(), GLFW_CURSOR,
                     capture ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    m_mouseCaptured = capture;
    m_firstUpdate = true;   // the cursor position jumps when the mode changes, so skip one frame
}

glm::vec3 FPSCamera::_getForward() const
{
    // yaw = 0, pitch = 0  ->  (0, 0, -1)
    return glm::vec3(std::cos(m_pitch) * std::sin(m_yaw),
                     std::sin(m_pitch),
                    -std::cos(m_pitch) * std::cos(m_yaw));
}

glm::vec3 FPSCamera::_getRight() const
{
    return glm::normalize(glm::cross(_getForward(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

void FPSCamera::update(float dt)
{
    // ESC lets go of the mouse, a left click takes it back
    if (m_mouseCaptured && m_pApp->isKeyDown(GLFW_KEY_ESCAPE))
        _captureMouse(false);
    else if (!m_mouseCaptured && m_pApp->isLMBDown())
        _captureMouse(true);
    
    if (m_pApp->isKeyJustDown(GLFW_KEY_TAB))
        _captureMouse(!m_mouseCaptured);   // toggle: captured <-> released
    
    // --- Look around ---
    glm::vec2 mousePos = m_pApp->getMousePos();

    if (m_mouseCaptured && !m_firstUpdate)
    {
        glm::vec2 delta = mousePos - m_lastMousePos;
        m_yaw   += delta.x * m_mouseSensitivity;   // mouse right -> turn right
        m_pitch -= delta.y * m_mouseSensitivity;   // mouse down  -> look down (screen Y points down)

        // Don't let the camera flip over the top or bottom
        const float limit = glm::radians(89.0f);
        m_pitch = std::fmax(-limit, std::fmin(limit, m_pitch));
    }

    m_lastMousePos = mousePos;
    m_firstUpdate = false;

    if (!m_mouseCaptured) return;   // only move while the mouse is captured

    // --- Move ---
    glm::vec3 forward = _getForward();
    glm::vec3 right   = _getRight();
    float step = m_moveSpeed * dt;

    if (m_pApp->isKeyDown('W')) m_position += forward * step;
    if (m_pApp->isKeyDown('S')) m_position -= forward * step;
    if (m_pApp->isKeyDown('D')) m_position += right * step;
    if (m_pApp->isKeyDown('A')) m_position -= right * step;
}

glm::mat4 FPSCamera::getViewMatrix() const
{
    // "stand at m_position, look at the point one step ahead, with Y as up"
    return glm::lookAt(m_position, m_position + _getForward(), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 FPSCamera::getProjMatrix(int width, int height) const
{
    return glm::perspective(m_fov, (float)width / (float)height, m_near, m_far);
}