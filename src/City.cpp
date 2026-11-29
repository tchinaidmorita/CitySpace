#include "City.h"
#include <algorithm>   // std::max
#include <cmath>       // std::round
#include <cstddef>     // offsetof
#include <cstdio>      // printf
#include <cstdlib>     // srand
#include <ctime>       // time

// How big one window "tile" of the texture is in the world.
const float WINDOW_WIDTH  = 3.0f;   // units along a wall
const float FLOOR_HEIGHT  = 3.0f;   // units up a wall

// The city layout
const int   GRID_SIZE   = 36;      // the city is GRID_SIZE x GRID_SIZE cells
const float CELL_SIZE   = 6.0f;    // size of one cell in the world
const float MARGIN      = 0.5f;    // empty space at the edge of each building (makes the gaps)
const float MIN_HEIGHT  = 10.0f;
const float MAX_HEIGHT  = 70.0f;

// How many cells wide/deep a building is: mostly 1, sometimes 2, rarely 3
static int randomSpan()
{
    float r = wolf::randFloat();
    if (r < 0.6f) return 1;
    if (r < 0.9f) return 2;
    return 3;
}

// Adds ONE quad (4 corners = 2 triangles) to the list.
// uMax / vMax = how many times the texture repeats across / up the quad.
static void addQuad(std::vector<CityVertex>& out,
                    const glm::vec3& a, const glm::vec3& b,
                    const glm::vec3& c, const glm::vec3& d,
                    const glm::vec3& n,          // normal: which way this quad faces
                    float uMax, float vMax)
{
    CityVertex va = { a.x, a.y, a.z, n.x, n.y, n.z, 0.0f, 0.0f };
    CityVertex vb = { b.x, b.y, b.z, n.x, n.y, n.z, uMax, 0.0f };
    CityVertex vc = { c.x, c.y, c.z, n.x, n.y, n.z, uMax, vMax };
    CityVertex vd = { d.x, d.y, d.z, n.x, n.y, n.z, 0.0f, vMax };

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
    addQuad(out, {x0,y0,z1}, {x1,y0,z1}, {x1,y1,z1}, {x0,y1,z1}, {0.0f,0.0f,1.0f},  windowsAcrossW, floors);  // front (+Z)
    addQuad(out, {x1,y0,z0}, {x0,y0,z0}, {x0,y1,z0}, {x1,y1,z0}, {0.0f,0.0f,-1.0f}, windowsAcrossW, floors);  // back  (-Z)
    addQuad(out, {x1,y0,z1}, {x1,y0,z0}, {x1,y1,z0}, {x1,y1,z1}, {1.0f,0.0f,0.0f},  windowsAcrossD, floors);  // right (+X)
    addQuad(out, {x0,y0,z0}, {x0,y0,z1}, {x0,y1,z1}, {x0,y1,z0}, {-1.0f,0.0f,0.0f}, windowsAcrossD, floors);  // left  (-X)

    // The roof. u = v = 0 everywhere means "one single spot of the picture"
    // (the wall color), so the roof is a plain color with no windows.
    addQuad(out, {x0,y1,z0}, {x0,y1,z1}, {x1,y1,z1}, {x1,y1,z0}, {0.0f,1.0f,0.0f},  0.0f, 0.0f);   // roof (+Y)
    // No bottom face: it sits on the floor and nobody sees it.
}

void City::init()
{
    srand(static_cast<unsigned>(time(nullptr)));   // a different city each run

    // 1) Shaders (same pair as the floor: position + picture spot + texture)
    m_program = wolf::LoadShaders("data/plane.vsh", "data/plane.fsh");

    // 2) Create the (still empty) buffer and describe how to read it
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    int posAttr = glGetAttribLocation(m_program, "a_position");
    int normAttr = glGetAttribLocation(m_program, "a_normal");
    int uvAttr  = glGetAttribLocation(m_program, "a_uv1");

    if (posAttr != -1)
    {
        glVertexAttribPointer(posAttr, 3, GL_FLOAT, GL_FALSE, sizeof(CityVertex), (void*)offsetof(CityVertex, x));
        glEnableVertexAttribArray(posAttr);
    }

    if (normAttr != -1)
    {
        glVertexAttribPointer(normAttr, 3, GL_FLOAT, GL_FALSE, sizeof(CityVertex), (void*)offsetof(CityVertex, nx));
        glEnableVertexAttribArray(normAttr);
    }

    if (uvAttr != -1)
    {
        glVertexAttribPointer(uvAttr, 2, GL_FLOAT, GL_FALSE, sizeof(CityVertex), (void*)offsetof(CityVertex, u));
        glEnableVertexAttribArray(uvAttr);
    }

    glBindVertexArray(0);

    // 3) Texture
    m_pTex = wolf::TextureManager::CreateTexture("data/windows.png");
    m_pTex->SetWrapMode(wolf::Texture::WM_Repeat);
    m_pTex->SetFilterMode(wolf::Texture::FM_TrilinearMipmap, wolf::Texture::FM_Linear);

    // 4) Build the buildings and send them to the buffer
    generate();
}

// Builds a brand new random city and uploads it to the GPU.
// Calling it again replaces the old city.
void City::generate()
{
    std::vector<CityVertex> verts;

    // One flag per cell: is something already built here?
    std::vector<bool> occupied(GRID_SIZE * GRID_SIZE, false);

    // Does a w x d block of cells starting at (cx, cz) fit inside the grid and on free cells?
    auto fits = [&](int cx, int cz, int w, int d)
    {
        if (cx + w > GRID_SIZE || cz + d > GRID_SIZE) return false;
        for (int z = cz; z < cz + d; ++z)
            for (int x = cx; x < cx + w; ++x)
                if (occupied[z * GRID_SIZE + x]) return false;
        return true;
    };

    int buildingCount = 0;

    for (int cz = 0; cz < GRID_SIZE; ++cz)
    {
        for (int cx = 0; cx < GRID_SIZE; ++cx)
        {
            if (occupied[cz * GRID_SIZE + cx]) continue;   // already part of a bigger building

            // Pick a random size in cells, and shrink it until it fits (1x1 always does)
            int w = randomSpan();
            int d = randomSpan();
            while ((w > 1 || d > 1) && !fits(cx, cz, w, d))
            {
                if (w >= d) --w; else --d;
            }

            // Mark those cells as taken
            for (int z = cz; z < cz + d; ++z)
                for (int x = cx; x < cx + w; ++x)
                    occupied[z * GRID_SIZE + x] = true;

            // Cells -> world units (the city is centered on 0,0)
            float x      = (cx - GRID_SIZE / 2.0f) * CELL_SIZE + MARGIN;
            float z      = (cz - GRID_SIZE / 2.0f) * CELL_SIZE + MARGIN;
            float width  = w * CELL_SIZE - 2.0f * MARGIN;
            float depth  = d * CELL_SIZE - 2.0f * MARGIN;

            // r*r makes short buildings more common than tall ones
            float r      = wolf::randFloat();
            float height = MIN_HEIGHT + (MAX_HEIGHT - MIN_HEIGHT) * r * r;

            addCuboid(verts, x, z, width, depth, height);
            ++buildingCount;
        }
    }

    m_vertexCount = static_cast<GLsizei>(verts.size());

    // Replace whatever was in the buffer with the new city
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(CityVertex), verts.data(), GL_STATIC_DRAW);

    printf("City generated: %d buildings, %d vertices\n", buildingCount, (int)verts.size());
}

void City::render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light)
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