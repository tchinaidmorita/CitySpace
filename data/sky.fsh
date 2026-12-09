uniform vec3 u_sunDir;     // unit vector pointing TOWARD the sun

in vec3 v_dir;
out vec4 PixelColor;

void main()
{
    vec3 dir = normalize(v_dir);   // the direction this pixel looks at

    // 0 = night, 1 = day (smooth, so the sky changes color gradually around sunset)
    float day = smoothstep(-0.15, 0.25, u_sunDir.y);

    // Gradient: color at the horizon -> color at the top of the sky
    vec3 horizon = mix(vec3(0.04, 0.05, 0.12), vec3(0.70, 0.82, 0.95), day);
    vec3 zenith  = mix(vec3(0.01, 0.02, 0.07), vec3(0.25, 0.50, 0.90), day);
    float up = pow(clamp(dir.y, 0.0, 1.0), 0.6);
    vec3 sky = mix(horizon, zenith, up);

    // Sunrise / sunset glow: strong when the sun is near the horizon,
    // near the horizon line, and in the direction of the sun
    float sunAmount = dot(dir, u_sunDir);                                   // 1 = looking right at the sun
    float nearHorizon = 1.0 - clamp(abs(u_sunDir.y) * 3.0, 0.0, 1.0);      // 1 = sun on the horizon
    float glow = nearHorizon * (0.35 + 0.65 * pow(max(sunAmount, 0.0), 4.0)) * (1.0 - up);
    sky = mix(sky, vec3(1.0, 0.45, 0.2), glow);

    // The sun itself: a bright disc with a soft halo
    float aboveHorizon = smoothstep(-0.02, 0.02, dir.y);
    float disc = smoothstep(0.9985, 0.9992, sunAmount);
    float halo = pow(max(sunAmount, 0.0), 64.0) * 0.5;
    vec3 sunTint = mix(vec3(1.0, 0.5, 0.2), vec3(1.0, 0.97, 0.85), clamp(u_sunDir.y * 2.5, 0.0, 1.0));
    sky += sunTint * (disc + halo) * aboveHorizon;

    PixelColor = vec4(sky, 1.0);
}