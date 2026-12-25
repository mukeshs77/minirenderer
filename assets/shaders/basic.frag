#version 330 core

in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform vec3 objectColor;
uniform int useGrid;
uniform int isGlowing;
void main()
{
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);

    // Ambient
    float ambientStrength = 0.22;
    vec3 ambient = ambientStrength * lightColor;

    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // Specular
    float specularStrength = 0.35;
    vec3 viewDir = normalize(viewPos - FragPos);
        vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 64.0);
    vec3 specular = specularStrength * spec * lightColor;
    // Distance attenuation
    float lightDistance = length(lightPos - FragPos);
    float attenuation = 1.0 / (1.0 + 0.007 * lightDistance
                                   + 0.0015 * lightDistance * lightDistance);
    float lightIntensity = 1.4;

    diffuse *= attenuation * lightIntensity;
    specular *= attenuation * lightIntensity;
    vec3 baseColor = objectColor;

    // Subtle procedural sci-fi floor grid in world XZ space
    if (useGrid == 1)
    {
        vec2 coord = FragPos.xz;
        vec2 grid = abs(fract(coord - 0.5) - 0.5) / max(fwidth(coord), vec2(0.0001));
        float line = min(grid.x, grid.y);
        float gridMask = 1.0 - min(line, 1.0);

        vec3 gridColor = vec3(0.16, 0.58, 0.74);
        baseColor = mix(objectColor, gridColor, gridMask * 0.45);
    }

        // Dim blue fill light from one side
    vec3 fillDir = normalize(vec3(-0.5, 0.3, 0.8));
    float fillDiff = max(dot(norm, fillDir), 0.0);
    vec3 fill = fillDiff * vec3(0.25, 0.35, 0.55);

    vec3 litColor = (ambient + diffuse + fill + specular) * baseColor;
    if (isGlowing == 1)
    {
        // Mostly full colour, with slight shading so edges stay visible
        litColor = objectColor * (0.85 + 0.25 * diff);
    }
    // Subtle distance fog matching the background clear color
    float dist = length(viewPos - FragPos);
    float fogFactor = smoothstep(18.0, 42.0, dist);
    vec3 fogColor = vec3(0.04, 0.06, 0.10);

    vec3 finalColor = mix(litColor, fogColor, fogFactor);
    FragColor = vec4(finalColor, 1.0);
}
