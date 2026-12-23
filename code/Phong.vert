#version 330

layout (location = 0) in vec3 aPosition;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec2 aTextureCoordinates;

uniform mat4 uModelView;
uniform mat4 uProjection;

out vec3 vPosition;
out vec3 vNormal;
out vec2 vTextureCoordinates;

void main ()
{
  gl_Position = uProjection * uModelView * vec4 (aPosition, 1.0);
  vPosition = vec3 (uModelView * vec4 (aPosition, 1.0));
  mat3 normalTransform = transpose (inverse (mat3 (uModelView)));
  vNormal = normalTransform * aNormal;
  vTextureCoordinates = aTextureCoordinates;
}
