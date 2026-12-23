/// \file LightSource.cpp
/// \brief Implementations of the LightSource class hierarchy.

#include "LightSource.hpp"
#include <cmath>

LightSource::LightSource (const Vector3& intensity)
  : m_intensity (intensity)
{
}

LightSource::~LightSource ()
{
}

void
LightSource::setIntensity (const Vector3& intensity)
{
  m_intensity = intensity;
}

std::string
LightSource::getUniformPrefix (unsigned int index)
{
  return "uLights[" + std::to_string (index) + "].";
}

void
LightSource::setUniforms (ShaderProgram* shader, unsigned int index,
                         const Transform&) const
{
  std::string prefix = getUniformPrefix (index);
  shader->setUniformInt (prefix + "type", getType ());
  shader->setUniformVector3 (prefix + "intensity", m_intensity);
}

DirectionalLightSource::DirectionalLightSource (const Vector3& intensity,
                                                const Vector3& direction)
  : LightSource (intensity)
  , m_direction (direction)
{
}

DirectionalLightSource::~DirectionalLightSource ()
{
}

int
DirectionalLightSource::getType () const
{
  return 0;
}

void
DirectionalLightSource::setDirection (const Vector3& direction)
{
  m_direction = direction;
}

void
DirectionalLightSource::setUniforms (ShaderProgram* shader,
                                     unsigned int index,
                                     const Transform& viewMatrix) const
{
  LightSource::setUniforms (shader, index, viewMatrix);
  shader->setUniformVector3 (
      getUniformPrefix (index) + "direction",
      viewMatrix.getOrientation ().transform (m_direction));
}

PointLightSource::PointLightSource (
    const Vector3& intensity, const Vector3& position,
    const Vector3& attenuationCoefficients)
  : LightSource (intensity)
  , m_position (position)
  , m_attenuationCoefficients (attenuationCoefficients)
{
}

PointLightSource::~PointLightSource ()
{
}

int
PointLightSource::getType () const
{
  return 1;
}

void
PointLightSource::setPosition (const Vector3& position)
{
  m_position = position;
}

void
PointLightSource::setUniforms (ShaderProgram* shader, unsigned int index,
                               const Transform& viewMatrix) const
{
  LightSource::setUniforms (shader, index, viewMatrix);
  std::string prefix = getUniformPrefix (index);
  Vector3 eyePosition = viewMatrix.getOrientation ().transform (m_position)
                        + viewMatrix.getPosition ();
  shader->setUniformVector3 (prefix + "position", eyePosition);
  shader->setUniformVector3 (prefix + "attenuationCoefficients",
                             m_attenuationCoefficients);
}

SpotLightSource::SpotLightSource (
    const Vector3& intensity, const Vector3& position,
    const Vector3& attenuationCoefficients, const Vector3& direction,
    float cutoffAngleDegrees, float falloff)
  : PointLightSource (intensity, position, attenuationCoefficients)
  , m_direction (direction)
  , m_cutoffAngleDegrees (cutoffAngleDegrees)
  , m_falloff (falloff)
{
}

SpotLightSource::~SpotLightSource ()
{
}

int
SpotLightSource::getType () const
{
  return 2;
}

void
SpotLightSource::setDirection (const Vector3& direction)
{
  m_direction = direction;
}

void
SpotLightSource::setUniforms (ShaderProgram* shader, unsigned int index,
                              const Transform& viewMatrix) const
{
  PointLightSource::setUniforms (shader, index, viewMatrix);
  std::string prefix = getUniformPrefix (index);
  shader->setUniformVector3 (
      prefix + "direction",
      viewMatrix.getOrientation ().transform (m_direction));
  float cutoffRadians = m_cutoffAngleDegrees * 3.14159265358979323846f / 180.0f;
  shader->setUniformFloat (prefix + "cutoffCosAngle",
                           std::cos (cutoffRadians));
  shader->setUniformFloat (prefix + "falloff", m_falloff);
}
