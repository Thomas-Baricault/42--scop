#version 330 core

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
    float refraction;
    float opacity;
    int illuminationModel;
};
uniform Material uMaterial;

uniform sampler2D uTexture;

struct Light
{
    vec3 position;
    vec3 color;
};
uniform Light uLight;

uniform vec3 uViewPos;

in vec3 vFragPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

void main()
{
    vec3 ambient = uMaterial.ambient * uLight.color;

    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(uLight.position - vFragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = uMaterial.diffuse * texture(uTexture, vUV).rgb * diff * uLight.color;

    vec3 specular = vec3(0.0);
    if (uMaterial.shininess > 0.0)
    {
        vec3 viewDir = normalize(uViewPos - vFragPos);
        vec3 reflectDir = reflect(-lightDir, normal);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), uMaterial.shininess);
        specular = uMaterial.specular * spec * uLight.color;
    }

    FragColor = vec4(ambient + diffuse + specular, uMaterial.opacity);
}
