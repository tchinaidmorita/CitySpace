#pragma once
#include "../wolf/wolf.h"

// First-person camera:
//   mouse = look around, W/S = forward/back along the view direction,
//   A/D = left/right along the camera's own X axis.
//   ESC releases the mouse, a left click captures it again.
class FPSCamera
{
public:
    FPSCamera(wolf::App* pApp);

    void update(float dt);
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjMatrix(int width, int height) const;
    glm::vec3 getPosition() const { return m_position; };
    void setPosition(const glm::vec3& position) { m_position = position; }

private:
    glm::vec3 _getForward() const;   // where the camera looks
    glm::vec3 _getRight() const;     // the camera's local X axis
    void _captureMouse(bool capture);

    wolf::App* m_pApp;

    glm::vec3 m_position = glm::vec3(0.0f, 70.0f, 200.0f);
    float m_yaw   = 0.0f;                  // turn left/right (radians). 0 = looking down -Z
    float m_pitch = glm::radians(-20.0f);  // look up/down (radians)

    float m_moveSpeed        = 30.0f;      // world units per second
    float m_mouseSensitivity = 0.0025f;    // radians per pixel of mouse movement

    float m_fov  = glm::radians(45.0f);
    float m_near = 0.3f;
    float m_far  = 1000.0f;

    glm::vec2 m_lastMousePos   = glm::vec2(0.0f);
    bool      m_mouseCaptured  = false;
    bool      m_firstUpdate    = true;     // skip the mouse jump on the first frame
};