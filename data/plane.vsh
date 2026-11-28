uniform mat4 projection;
uniform mat4 view;
uniform mat4 world;

in vec4 a_position;
in vec3 a_normal;
in vec2 a_uv1;

out vec2 v_uv;
out vec3 v_normal;

void main()
{
    gl_Position = projection * view * world * a_position;
    v_uv = a_uv1;
    v_normal = mat3(world) * a_normal;
}