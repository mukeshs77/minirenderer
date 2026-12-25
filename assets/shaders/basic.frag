#version 330 core

in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform vec3 objectColor;
uniform int useGrid;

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
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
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

    vec3 litColor = (ambient + diffuse + specular) * baseColor;

    // Subtle distance fog matching the background clear color
    float dist = length(viewPos - FragPos);
    float fogFactor = smoothstep(18.0, 42.0, dist);
    vec3 fogColor = vec3(0.04, 0.06, 0.10);

    vec3 finalColor = mix(litColor, fogColor, fogFactor);
    FragColor = vec4(finalColor, 1.0);
}
