#include "Plane.h"
#include <cstddef>   // offsetof

// One row of the vertex table: a position and a texture coordinate.
struct PlaneVertex
{
    GLfloat x, y, z;      // position
    GLfloat nx, ny, nz;   // normal (which way the surface faces)
    GLfloat u, v;         // texture spot
};

Plane::Plane(float halfSize, float tiles)
    : m_halfSize(halfSize), m_tiles(tiles)
{
}

Plane::~Plane()
{
    if (m_vbo != 0)     glDeleteBuffers(1, &m_vbo);
    if (m_vao != 0)     glDeleteVertexArrays(1, &m_vao);
    if (m_program != 0) glDeleteProgram(m_program);
    if (m_pTex)         wolf::TextureManager::DestroyTexture(m_pTex);
}

void Plane::init()
{
    glEnable(GL_DEPTH_TEST);

    // 1) Shaders
    m_program = wolf::LoadShaders("data/plane.vsh", "data/plane.fsh");

    // 2) Vertices: two triangles that make one square
    const float S = m_halfSize;
    const float T = m_tiles;

    PlaneVertex verts[] = {
        // triangle 1          (x, y, z,  normal,   u, v)  -- the floor faces straight up: (0,1,0)
        { -S, 0, -S,   0, 1, 0,   0, 0 },
        { -S, 0,  S,   0, 1, 0,   0, T },
        {  S, 0,  S,   0, 1, 0,   T, T },
        // triangle 2
        { -S, 0, -S,   0, 1, 0,   0, 0 },
        {  S, 0,  S,   0, 1, 0,   T, T },
        {  S, 0, -S,   0, 1, 0,   T, 0 },
    };
    m_vertexCount = 6;

    // 3) Send them to the GPU and describe how to read them
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    int posAttr = glGetAttribLocation(m_program, "a_position");
    int normAttr = glGetAttribLocation(m_program, "a_normal");
    int uvAttr  = glGetAttribLocation(m_program, "a_uv1");

    if (posAttr != -1)
    {
        glVertexAttribPointer(posAttr, 3, GL_FLOAT, GL_FALSE, sizeof(PlaneVertex), (void*)offsetof(PlaneVertex, x));
        glEnableVertexAttribArray(posAttr);
    }

    if (normAttr != -1)
    {
        glVertexAttribPointer(normAttr, 3, GL_FLOAT, GL_FALSE, sizeof(PlaneVertex), (void*)offsetof(PlaneVertex, nx));
        glEnableVertexAttribArray(normAttr);
    }

    if (uvAttr != -1)
    {
        glVertexAttribPointer(uvAttr, 2, GL_FLOAT, GL_FALSE, sizeof(PlaneVertex), (void*)offsetof(PlaneVertex, u));
        glEnableVertexAttribArray(uvAttr);
    }

    glBindVertexArray(0);

    // 4) Texture
    m_pTex = wolf::TextureManager::CreateTexture("data/ground.png");
    m_pTex->SetWrapMode(wolf::Texture::WM_Repeat);
    m_pTex->SetFilterMode(wolf::Texture::FM_TrilinearMipmap, wolf::Texture::FM_Linear);
}

void Plane::render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light)
{
    glUseProgram(m_program);

    glm::mat4 mWorld = glm::mat4(1.0f);   // the ground stays where it is

    int worldLoc = glGetUniformLocation(m_program, "world");
    int viewLoc  = glGetUniformLocation(m_program, "view");
    int projLoc  = glGetUniformLocation(m_program, "projection");
    int texLoc   = glGetUniformLocation(m_program, "u_texture");

    if (worldLoc != -1) glUniformMatrix4fv(worldLoc, 1, GL_FALSE, &mWorld[0][0]);
    if (viewLoc  != -1) glUniformMatrix4fv(viewLoc,  1, GL_FALSE, &view[0][0]);
    if (projLoc  != -1) glUniformMatrix4fv(projLoc,  1, GL_FALSE, &proj[0][0]);

    // Put the texture in slot 0, and tell the shader "u_texture = slot 0"
    int lightLoc   = glGetUniformLocation(m_program, "u_lightDir");
    int sunLoc     = glGetUniformLocation(m_program, "u_sunColor");
    int ambientLoc = glGetUniformLocation(m_program, "u_ambient");
    if (lightLoc   != -1) glUniform3fv(lightLoc,   1, &light.sunDir[0]);
    if (sunLoc     != -1) glUniform3fv(sunLoc,     1, &light.sunColor[0]);
    if (ambientLoc != -1) glUniform3fv(ambientLoc, 1, &light.ambient[0]);

    m_pTex->Bind(0);
    if (texLoc != -1) glUniform1i(texLoc, 0);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);

    glBindVertexArray(0);
    glUseProgram(0);
}