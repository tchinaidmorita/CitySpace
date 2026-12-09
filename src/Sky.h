#pragma once
#include "../wolf/wolf.h"
#include "Lighting.h"

// The background: a gradient sky with a sunset glow and a visible sun.
// It is drawn as one rectangle that covers the whole screen.
class Sky
{
public:
    Sky();
    ~Sky();

    void init();
    void render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light);

private:
    GLuint m_program = 0;
    GLuint m_vbo = 0;
    GLuint m_vao = 0;
};