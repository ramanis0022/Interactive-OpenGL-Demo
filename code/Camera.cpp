/// \file Camera.cpp
/// \brief Implementation of Camera class using Transform
/// \author Sohil Ramani
/// \version A07

#include "Camera.hpp"

Camera::Camera (const Vector3& eyePosition, const Vector3& localBackDirection,
                float nearClipPlaneDistance, float farClipPlaneDistance,
                float aspectRatio, float verticalFieldOfViewDegrees)
  : m_initialEyePosition (eyePosition)
  , m_initialBackDirection (localBackDirection)
  , m_viewMoved (true)
{
  setProjectionSymmetricPerspective (verticalFieldOfViewDegrees, aspectRatio,
                                     nearClipPlaneDistance,
                                     farClipPlaneDistance);
  resetPose ();
}

Camera::~Camera ()
{
}

void
Camera::setPosition (const Vector3& position)
{
  m_world.setPosition (position);
  m_viewMoved = true;
}

void
Camera::moveRight (float distance)
{
  m_world.moveRight (distance);
  m_viewMoved = true;
}

void
Camera::moveUp (float distance)
{
  m_world.moveUp (distance);
  m_viewMoved = true;
}

void
Camera::moveBack (float distance)
{
  m_world.moveBack (distance);
  m_viewMoved = true;
}

void
Camera::yaw (float degrees)
{
  m_world.yaw (degrees);
  m_world.orthonormalize ();
  m_viewMoved = true;
}

void
Camera::pitch (float degrees)
{
  m_world.pitch (degrees);
  m_world.orthonormalize ();
  m_viewMoved = true;
}

void
Camera::roll (float degrees)
{
  m_world.roll (degrees);
  m_world.orthonormalize ();
  m_viewMoved = true;
}

Transform
Camera::getViewMatrix ()
{
  if (m_viewMoved)
  {
    m_viewTransform = m_world;
    m_viewTransform.invertRt ();
    m_viewMoved = false;
  }
  return m_viewTransform;
}

void
Camera::setProjectionSymmetricPerspective (double verticalFovDegrees,
                                           double aspectRatio, double nearZ,
                                           double farZ)
{
  m_projectionMatrix.setToPerspectiveProjection (verticalFovDegrees,
                                                 aspectRatio, nearZ, farZ);
}

void
Camera::setProjectionAsymmetricPerspective (double left, double right,
                                            double bottom, double top,
                                            double nearPlaneZ, double farPlaneZ)
{
  m_projectionMatrix.setToPerspectiveProjection (left, right, bottom, top,
                                                 nearPlaneZ, farPlaneZ);
}

void
Camera::setProjectionOrthographic (double left, double right, double bottom,
                                   double top, double nearPlaneZ,
                                   double farPlaneZ)
{
  m_projectionMatrix.setToOrthographicProjection (left, right, bottom, top,
                                                  nearPlaneZ, farPlaneZ);
}

Matrix4
Camera::getProjectionMatrix ()
{
  return m_projectionMatrix;
}

void
Camera::resetPose ()
{
  Vector3 worldUp (0.0f, 1.0f, 0.0f);
  Matrix3 orientation (worldUp, m_initialBackDirection, true);
  m_world = Transform (orientation, m_initialEyePosition);
  m_viewMoved = true;
}