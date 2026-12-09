#pragma once
#include "../wolf/wolf.h"
#include "Lighting.h"
#include <vector>

// One row of the vertex table: a position and a texture coordinate.
struct CityVertex
{
    GLfloat x, y, z;      // position
    GLfloat nx, ny, nz;   // normal (which way the surface faces)
    GLfloat u, v;         // texture spot
};

// All the buildings of the city, stored in ONE vertex buffer.
class City
{
public:
    City();
    ~City();

    void init();
    void generate();   // build a new random city (also used to regenerate it)
    void render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light);

private:
    // Adds the vertices of ONE building (a box standing on the floor) to the list.
    //   x, z   = the corner with the smallest x and z
    //   w, d   = width (along X) and depth (along Z)
    //   h      = height
    void addCuboid(std::vector<CityVertex>& out,
                   float x, float z, float w, float d, float h);

    GLuint m_program = 0;
    GLuint m_vbo = 0;
    GLuint m_vao = 0;
    GLsizei m_vertexCount = 0;

    wolf::Texture* m_pTex = nullptr;    // the windows picture
    wolf::Texture* m_pMask = nullptr;   // black and white: white = glass, black = wall
};