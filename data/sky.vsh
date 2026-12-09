uniform mat4 u_invViewProj;

in vec4 a_position;

out vec3 v_dir;

void main()
{
    gl_Position = vec4(a_position.xy, 1.0, 1.0);   // cover the whole screen

    // Which direction in the world does this corner of the screen look at?
    vec4 p = u_invViewProj * vec4(a_position.xy, 1.0, 1.0);
    v_dir = p.xyz / p.w;
}