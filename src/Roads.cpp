#include "Roads.h"
#include "CityLayout.h"
#include <vector>
#include <cstddef>   // offsetof

struct RoadVertex
{
    GLfloat x, y, z;      // position
    GLfloat nx, ny, nz;   // normal (the road faces straight up)
    GLfloat u, v;         // texture spot
};

// Slightly above the ground, so the road is not hidden by (or fighting with) the floor
const float ROAD_HEIGHT = 0.15f;

// One square of road between (x0,z0) and (x1,z1). The four (u,v) pairs are the texture
// spots of the corners, in the order: (x0,z0) (x1,z0) (x1,z1) (x0,z1).
static void addRoadSquare(std::vector<RoadVertex>& out,
                          float x0, float z0, float x1, float z1,
                          const float uv[4][2])
{
    const float y = ROAD_HEIGHT;
    RoadVertex a = { x0, y, z0,  0, 1, 0,  uv[0][0], uv[0][1] };
    RoadVertex b = { x1, y, z0,  0, 1, 0,  uv[1][0], uv[1][1] };
    RoadVertex c = { x1, y, z1,  0, 1, 0,  uv[2][0], uv[2][1] };
    RoadVertex d = { x0, y, z1,  0, 1, 0,  uv[3][0], uv[3][1] };

    // Counter-clockwise when seen from above: a -> d -> c, a -> c -> b
    out.push_back(a); out.push_back(d); out.push_back(c);
    out.push_back(a); out.push_back(c); out.push_back(b);
}

Roads::Roads()
{
}

Roads::~Roads()
{
    if (m_vbo != 0)     glDeleteBuffers(1, &m_vbo);
    if (m_vao != 0)     glDeleteVertexArrays(1, &m_vao);
    if (m_program != 0) glDeleteProgram(m_program);
    if (m_pTex)         wolf::TextureManager::DestroyTexture(m_pTex);
}

void Roads::init()
{
    // Same shaders as the floor: position + normal + texture, with sun lighting
    m_program = wolf::LoadShaders("data/plane.vsh", "data/plane.fsh");

    // The center line of road.png runs up the picture (along v).
    // A road running along Z uses it as it is. A road running along X needs it turned.
    const float alongZ[4][2]       = { {0, 0}, {1, 0}, {1, 1}, {0, 1} };
    const float alongX[4][2]       = { {0, 0}, {0, 1}, {1, 1}, {1, 0} };
    // An intersection has no center line, so it uses only the plain asphalt part of the picture
    const float intersection[4][2] = { {0, 0}, {0.4f, 0}, {0.4f, 0.4f}, {0, 0.4f} };

    std::vector<RoadVertex> verts;

    for (int cz = 0; cz < GRID_SIZE; ++cz)
    {
        for (int cx = 0; cx < GRID_SIZE; ++cx)
        {
            bool roadInX = isRoadIndex(cx);   // this cell is in a road that runs along Z
            bool roadInZ = isRoadIndex(cz);   // this cell is in a road that runs along X
            if (!roadInX && !roadInZ) continue;   // not a road: a building block

            const float (*uv)[2] = intersection;
            if (roadInX && !roadInZ) uv = alongZ;
            if (roadInZ && !roadInX) uv = alongX;

            addRoadSquare(verts,
                          cellToWorld(cx), cellToWorld(cz),
                          cellToWorld(cx + 1), cellToWorld(cz + 1), uv);
        }
    }

    m_vertexCount = static_cast<GLsizei>(verts.size());

    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(RoadVertex), verts.data(), GL_STATIC_DRAW);

    int posAttr  = glGetAttribLocation(m_program, "a_position");
    int normAttr = glGetAttribLocation(m_program, "a_normal");
    int uvAttr   = glGetAttribLocation(m_program, "a_uv1");

    if (posAttr != -1)
    {
        glVertexAttribPointer(posAttr, 3, GL_FLOAT, GL_FALSE, sizeof(RoadVertex), (void*)offsetof(RoadVertex, x));
        glEnableVertexAttribArray(posAttr);
    }

    if (normAttr != -1)
    {
        glVertexAttribPointer(normAttr, 3, GL_FLOAT, GL_FALSE, sizeof(RoadVertex), (void*)offsetof(RoadVertex, nx));
        glEnableVertexAttribArray(normAttr);
    }

    if (uvAttr != -1)
    {
        glVertexAttribPointer(uvAttr, 2, GL_FLOAT, GL_FALSE, sizeof(RoadVertex), (void*)offsetof(RoadVertex, u));
        glEnableVertexAttribArray(uvAttr);
    }

    glBindVertexArray(0);

    m_pTex = wolf::TextureManager::CreateTexture("data/road.png");
    m_pTex->SetWrapMode(wolf::Texture::WM_Repeat);
    m_pTex->SetFilterMode(wolf::Texture::FM_TrilinearMipmap, wolf::Texture::FM_Linear);
}

void Roads::render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light)
{
    glEnable(GL_DEPTH_TEST);
    glUseProgram(m_program);

    glm::mat4 mWorld = glm::mat4(1.0f);

    int worldLoc   = glGetUniformLocation(m_program, "world");
    int viewLoc    = glGetUniformLocation(m_program, "view");
    int projLoc    = glGetUniformLocation(m_program, "projection");
    int texLoc     = glGetUniformLocation(m_program, "u_texture");
    int lightLoc   = glGetUniformLocation(m_program, "u_lightDir");
    int sunLoc     = glGetUniformLocation(m_program, "u_sunColor");
    int ambientLoc = glGetUniformLocation(m_program, "u_ambient");

    if (worldLoc != -1) glUniformMatrix4fv(worldLoc, 1, GL_FALSE, &mWorld[0][0]);
    if (viewLoc  != -1) glUniformMatrix4fv(viewLoc,  1, GL_FALSE, &view[0][0]);
    if (projLoc  != -1) glUniformMatrix4fv(projLoc,  1, GL_FALSE, &proj[0][0]);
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