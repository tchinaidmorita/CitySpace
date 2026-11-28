#pragma once
#include "../wolf/wolf.h"
#include "Lighting.h"

// A flat, textured square on the XZ plane (the ground of the city).
// It owns its own GPU data (VAO/VBO), shader program and texture.
class Plane
{
public:
    // halfSize: the plane goes from -halfSize to +halfSize on X and Z
    // tiles:    how many times the texture repeats along each side
    Plane(float halfSize = 50.0f, float tiles = 25.0f);
    ~Plane();

    void init();
    void render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light);

private:
    GLuint m_program = 0;          // compiled shader program
    GLuint m_vbo = 0;              // vertex buffer (the table of vertices)
    GLuint m_vao = 0;              // vertex array object (remembers how to read the VBO)
    GLsizei m_vertexCount = 0;     // how many vertices to draw

    wolf::Texture* m_pTex = nullptr;   // the ground image

    float m_halfSize;
    float m_tiles;
};