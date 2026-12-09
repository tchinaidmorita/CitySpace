uniform sampler2D u_texture;
uniform sampler2D u_mask;
uniform vec3 u_lightDir;
uniform vec3 u_sunColor;
uniform vec3 u_ambient;
uniform float u_windowLights;    // fraction of the windows with the light on

in vec2 v_uv;
in vec3 v_normal;
in vec3 v_toCamera;
out vec4 PixelColor;

float hash(vec2 p)
{
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    vec4 base = texture(u_texture, v_uv);
    float glass = texture(u_mask, v_uv).r;

    vec3 normal = normalize(v_normal);
    float diffuse = max(dot(normal, normalize(u_lightDir)), 0.0);
    vec3 color = base.rgb * (u_ambient + u_sunColor * diffuse);
    
    // Specular shine: a bright spot where the glass mirrors the sun towards the camera
    vec3 toCamera = normalize(v_toCamera);
    vec3 halfway = normalize(normalize(u_lightDir) + toCamera);
    float shine = pow(max(dot(normal, halfway), 0.0), 64.0);
    if (diffuse <= 0.0) shine = 0.0;                 // no shine on walls turned away from the sun
    color += u_sunColor * shine * glass * 2.0;       // only on the glass (the mask), tinted by the sun

    vec2 window = floor(v_uv);
    float h = hash(window);
    float lit = smoothstep(h, h + 0.02, u_windowLights);   // on while h is below u_windowLights

    vec3 lamp = mix(vec3(1.0, 0.85, 0.5), vec3(1.0, 0.65, 0.3), hash(window + 7.0));
    color = mix(color, lamp, glass * lit);

    PixelColor = vec4(color, base.a);
}