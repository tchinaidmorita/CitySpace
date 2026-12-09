uniform sampler2D u_texture;
uniform vec3 u_lightDir;
uniform vec3 u_sunColor;
uniform vec3 u_ambient;

in vec2 v_uv;
in vec3 v_normal;
out vec4 PixelColor;

void main()
{
    vec4 base = texture(u_texture, v_uv);

    vec3 normal = normalize(v_normal);
    float diffuse = max(dot(normal, normalize(u_lightDir)), 0.0);

    vec3 light = u_ambient + u_sunColor * diffuse;
    PixelColor = vec4(base.rgb * light, base.a);
}