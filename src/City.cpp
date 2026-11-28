#include "City.h"
#include <algorithm>   // std::max
#include <cmath>       // std::round
#include <cstddef>     // offsetof

// How big one window "tile" of the texture is in the world.
const float WINDOW_WIDTH  = 3.0f;   // units along a wall
const float FLOOR_HEIGHT  = 3.0f;   // units up a wall

// Adds ONE quad (4 corners = 2 triangles) to the list.
// uMax / vMax = how many times the texture repeats across / up the quad.
static void addQuad(std::vector<CityVertex>& out,
                    const glm::vec3& a, const glm::vec3& b,
                    const glm::vec3& c, const glm::vec3& d,
                    float uMax, float vMax)
{
    CityVertex va = { a.x, a.y, a.z, 0.0f, 0.0f };
    CityVertex vb = { b.x, b.y, b.z, uMax, 0.0f };
    CityVertex vc = { c.x, c.y, c.z, uMax, vMax };
    CityVertex vd = { d.x, d.y, d.z, 0.0f, vMax };

    out.push_back(va); out.push_back(vb); out.push_back(vc);   // triangle 1
    out.push_back(va); out.push_back(vc); out.push_back(vd);   // triangle 2
}

City::City()
{
}

City::~City()
{
    if (m_vbo != 0)     glDeleteBuffers(1, &m_vbo);
    if (m_vao != 0)     glDeleteVertexArrays(1, &m_vao);
    if (m_program != 0) glDeleteProgram(m_program);
    if (m_pTex)         wolf::TextureManager::DestroyTexture(m_pTex);
}

void City::addCuboid(std::vector<CityVertex>& out,
                     float x, float z, float w, float d, float h)
{
    // The 8 corners of the box (x0/x1 = left/right, z0/z1 = back/front, y0/y1 = bottom/top)
    const float x0 = x,     x1 = x + w;
    const float z0 = z,     z1 = z + d;
    const float y0 = 0.0f,  y1 = h;

    // How many windows fit on each wall (whole numbers, so none get cut in half)
    float windowsAcrossW = std::max(1.0f, std::round(w / WINDOW_WIDTH));
    float windowsAcrossD = std::max(1.0f, std::round(d / WINDOW_WIDTH));
    float floors         = std::max(1.0f, std::round(h / FLOOR_HEIGHT));

    // The 4 walls (corners go counter-clockwise when you look at the wall from outside)
    addQuad(out, {x0,y0,z1}, {x1,y0,z1}, {x1,y1,z1}, {x0,y1,z1}, windowsAcrossW, floors);  // front (+Z)
    addQuad(out, {x1,y0,z0}, {x0,y0,z0}, {x0,y1,z0}, {x1,y1,z0}, windowsAcrossW, floors);  // back  (-Z)
    addQuad(out, {x1,y0,z1}, {x1,y0,z0}, {x1,y1,z0}, {x1,y1,z1}, windowsAcrossD, floors);  // right (+X)
    addQuad(out, {x0,y0,z0}, {x0,y0,z1}, {x0,y1,z1}, {x0,y1,z0}, windowsAcrossD, floors);  // left  (-X)

    // The roof. u = v = 0 everywhere means "one single spot of the picture"
    // (the wall color), so the roof is a plain color with no windows.
    addQuad(out, {x0,y1,z0}, {x0,y1,z1}, {x1,y1,z1}, {x1,y1,z0}, 0.0f, 0.0f);
    // No bottom face: it sits on the floor and nobody sees it.
}

void City::init()
{
    // 1) Shaders (same pair as the floor: position + picture spot + texture)
    m_program = wolf::LoadShaders("data/plane.vsh", "data/plane.fsh");

    // 2) Build the list of vertices: ONE building for now
    std::vector<CityVertex> verts;
    addCuboid(verts, -4.0f, -4.0f, 8.0f, 8.0f, 30.0f);
    m_vertexCount = static_cast<GLsizei>(verts.size());

    // 3) Send them to the GPU and describe how to read them
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(CityVertex), verts.data(), GL_STATIC_DRAW);

    int posAttr = glGetAttribLocation(m_program, "a_position");
    int uvAttr  = glGetAttribLocation(m_program, "a_uv1");

    if (posAttr != -1)
    {
        glVertexAttribPointer(posAttr, 3, GL_FLOAT, GL_FALSE, sizeof(CityVertex), (void*)offsetof(CityVertex, x));
        glEnableVertexAttribArray(posAttr);
    }

    if (uvAttr != -1)
    {
        glVertexAttribPointer(uvAttr, 2, GL_FLOAT, GL_FALSE, sizeof(CityVertex), (void*)offsetof(CityVertex, u));
        glEnableVertexAttribArray(uvAttr);
    }

    glBindVertexArray(0);

    // 4) Texture
    m_pTex = wolf::TextureManager::CreateTexture("data/windows.png");
    m_pTex->SetWrapMode(wolf::Texture::WM_Repeat);
    m_pTex->SetFilterMode(wolf::Texture::FM_TrilinearMipmap, wolf::Texture::FM_Linear);
}

void City::render(const glm::mat4& view, const glm::mat4& proj)
{
    glUseProgram(m_program);

    glm::mat4 mWorld = glm::mat4(1.0f);

    int worldLoc = glGetUniformLocation(m_program, "world");
    int viewLoc  = glGetUniformLocation(m_program, "view");
    int projLoc  = glGetUniformLocation(m_program, "projection");
    int texLoc   = glGetUniformLocation(m_program, "u_texture");

    if (worldLoc != -1) glUniformMatrix4fv(worldLoc, 1, GL_FALSE, &mWorld[0][0]);
    if (viewLoc  != -1) glUniformMatrix4fv(viewLoc,  1, GL_FALSE, &view[0][0]);
    if (projLoc  != -1) glUniformMatrix4fv(projLoc,  1, GL_FALSE, &proj[0][0]);

    m_pTex->Bind(0);
    if (texLoc != -1) glUniform1i(texLoc, 0);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);

    glBindVertexArray(0);
    glUseProgram(0);
}