uniform mat4 projection;
uniform mat4 view;
uniform mat4 world;

in vec4 a_position;
in vec3 a_normal;
in vec2 a_uv1;

out vec2 v_uv;
out vec3 v_normal;
out vec3 v_toCamera;

void main()
{
    vec4 worldPos = world * a_position;
    gl_Position = projection * view * worldPos;
    v_uv = a_uv1;
    v_normal = mat3(world) * a_normal;

    // The camera's position in the world, recovered from the view matrix
    vec3 cameraPos = -(transpose(mat3(view)) * view[3].xyz);
    v_toCamera = cameraPos - worldPos.xyz;   // arrow from this point to the camera
}