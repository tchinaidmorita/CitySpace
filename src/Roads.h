#pragma once
#include "../wolf/wolf.h"
#include "Lighting.h"

// The roads: one flat, textured square for every road cell of the grid.
class Roads
{
public:
    Roads();
    ~Roads();

    void init();
    void render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light);

private:
    GLuint m_program = 0;
    GLuint m_vbo = 0;
    GLuint m_vao = 0;
    GLsizei m_vertexCount = 0;

    wolf::Texture* m_pTex = nullptr;
};