uniform sampler2D u_texture;

in vec2 v_uv;
out vec4 PixelColor;

void main()
{
    PixelColor = texture(u_texture, v_uv);
}