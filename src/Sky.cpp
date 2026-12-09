#include "Sky.h"

Sky::Sky()
{
}

Sky::~Sky()
{
    if (m_vbo != 0)     glDeleteBuffers(1, &m_vbo);
    if (m_vao != 0)     glDeleteVertexArrays(1, &m_vao);
    if (m_program != 0) glDeleteProgram(m_program);
}

void Sky::init()
{
    m_program = wolf::LoadShaders("data/sky.vsh", "data/sky.fsh");

    // A rectangle that covers the whole screen: 2 triangles, corners in "screen space" (-1 to +1)
    const GLfloat verts[] = {
        -1.0f, -1.0f,    1.0f, -1.0f,    1.0f,  1.0f,
        -1.0f, -1.0f,    1.0f,  1.0f,   -1.0f,  1.0f,
    };

    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    int posAttr = glGetAttribLocation(m_program, "a_position");
    if (posAttr != -1)
    {
        glVertexAttribPointer(posAttr, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (void*)0);
        glEnableVertexAttribArray(posAttr);
    }

    glBindVertexArray(0);
}

void Sky::render(const glm::mat4& view, const glm::mat4& proj, const Lighting& light)
{
    // The sky is the background: it must not hide anything, and nothing should hide it
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    glUseProgram(m_program);

    // Undo the camera's rotation + perspective, so each pixel can find out
    // "which direction in the world am I looking at?"
    // (We drop the camera's position: the sky is infinitely far away.)
    glm::mat4 viewRotationOnly = glm::mat4(glm::mat3(view));
    glm::mat4 invViewProj = glm::inverse(proj * viewRotationOnly);

    int invLoc = glGetUniformLocation(m_program, "u_invViewProj");
    int sunLoc = glGetUniformLocation(m_program, "u_sunDir");
    if (invLoc != -1) glUniformMatrix4fv(invLoc, 1, GL_FALSE, &invViewProj[0][0]);
    if (sunLoc != -1) glUniform3fv(sunLoc, 1, &light.sunDir[0]);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
    glUseProgram(0);

    // Back to normal for the floor and the buildings
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}