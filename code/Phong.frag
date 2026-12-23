#version 330

in vec3 vPosition;
in vec3 vNormal;
in vec2 vTextureCoordinates;

uniform int uNumLights;

struct Light
{
  int type;
  vec3 intensity;
  vec3 position;
  vec3 attenuationCoefficients;
  vec3 direction;
  float cutoffCosAngle;
  float falloff;
};

const int MAX_LIGHTS = 8;
uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientIntensity;

uniform vec3 uAmbientReflection;
uniform vec3 uDiffuseReflection;
uniform vec3 uSpecularReflection;
uniform float uSpecularPower;
uniform vec3 uEmissiveIntensity;
uniform sampler2D uTexture;
uniform int uHasTexture;

out vec4 fColor;

vec3 calculateLighting (Light light, vec3 position, vec3 normal, vec3 diffuseReflection)
{
  vec3 l;
  if (light.type == 0)
  {
    l = normalize (-light.direction);
  }
  else
  {
    l = normalize (light.position - position);
  }

  float lambertian = max (dot (l, normal), 0.0);
  if (lambertian <= 0.0)
  {
    return vec3 (0.0);
  }

  vec3 diffuse = diffuseReflection * light.intensity * lambertian;
  vec3 r = reflect (-l, normal);
  vec3 v = normalize (-position);
  float specularCoefficient = pow (max (dot (r, v), 0.0), uSpecularPower);
  vec3 specular = uSpecularReflection * light.intensity * specularCoefficient;

  float a = 1.0;
  if (light.type != 0)
  {
    float d = length (light.position - position);
    a = 1.0 / (light.attenuationCoefficients.x
               + light.attenuationCoefficients.y * d
               + light.attenuationCoefficients.z * d * d);
  }

  float s = 1.0;
  if (light.type == 2)
  {
    float cosTheta = dot (-l, normalize (light.direction));
    s = (cosTheta >= light.cutoffCosAngle)
          ? pow (max (cosTheta, 0.0), light.falloff)
          : 0.0;
  }

  return s * a * (diffuse + specular);
}

void main ()
{
  vec3 normal = normalize (vNormal);
  vec3 ambientReflection = uAmbientReflection;
  vec3 diffuseReflection = uDiffuseReflection;
  if (uHasTexture != 0)
  {
    vec3 textureColor = texture (uTexture, vTextureCoordinates).rgb;
    ambientReflection *= textureColor;
    diffuseReflection *= textureColor;
  }

  vec3 color = uEmissiveIntensity + ambientReflection * uAmbientIntensity;

  for (int i = 0; i < uNumLights; ++i)
  {
    color += calculateLighting (uLights[i], vPosition, normal, diffuseReflection);
  }

  fColor = vec4 (clamp (color, 0.0, 1.0), 1.0);
}
