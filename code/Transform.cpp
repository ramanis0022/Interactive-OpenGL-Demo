/// \file Transform.cpp
/// \brief Definitions of Transform class member and associated global functions.
///
/// I have written the functions that are just bookkeeping for you.  Write
///   definitions of the remaining functions declared in Transform.hpp
///   (including operator*) at the bottom of this file.
/// \author Chad Hogg
/// \version A06

#include <iomanip>

#include "Transform.hpp"

Transform::Transform () : m_rotScale (), m_position ()
{
}

Transform::Transform (const Matrix3& orientation, const Vector3& position)
  : m_rotScale (orientation), m_position (position)
{
}

void
Transform::orthonormalize ()
{
  m_rotScale.orthonormalize ();
}

void
Transform::reset ()
{
  m_rotScale.setToIdentity ();
  m_position.set (0.0f);
}

Matrix4
Transform::getTransform () const
{
  const Vector3& right = m_rotScale.getRight ();
  const Vector3& up = m_rotScale.getUp ();
  const Vector3& back = m_rotScale.getBack ();
  return Matrix4 (
    Vector4 (right.m_x, right.m_y, right.m_z, 0.0f),
    Vector4 (up.m_x, up.m_y, up.m_z, 0.0f),
    Vector4 (back.m_x, back.m_y, back.m_z, 0.0f),
    Vector4 (m_position.m_x, m_position.m_y, m_position.m_z, 1.0f));
}

Vector3
Transform::getPosition () const
{
  return m_position;
}

void
Transform::setPosition (const Vector3& position)
{
  m_position = position;
}

void
Transform::setPosition (float x, float y, float z)
{
  m_position.m_x = x;
  m_position.m_y = y;
  m_position.m_z = z;
}

Vector3
Transform::getRight () const
{
  return m_rotScale.getRight ();
}

Vector3
Transform::getUp () const
{
  return m_rotScale.getUp ();
}

Vector3
Transform::getBack () const
{
  return m_rotScale.getBack ();
}

Matrix3
Transform::getOrientation () const
{
  return m_rotScale;
}

void
Transform::setOrientation (const Matrix3& orientation)
{
  m_rotScale = orientation;
}

void
Transform::setOrientation (const Vector3& right, const Vector3& up,
                           const Vector3& back)
{
  m_rotScale.setRight (right);
  m_rotScale.setUp (up);
  m_rotScale.setBack (back);
}

std::ostream&
operator<< (std::ostream& out, const Transform& t)
{
  Vector3 right = t.getRight ();
  Vector3 up = t.getUp ();
  Vector3 back = t.getBack ();
  Vector3 pos = t.getPosition ();
  out << std::fixed;
  out << std::setprecision (2) << std::setw (10) << right.m_x << std::setw (10)
      << up.m_x << std::setw (10) << back.m_x << std::setw (10) << pos.m_x
      << std::endl;
  out << std::setprecision (2) << std::setw (10) << right.m_y << std::setw (10)
      << up.m_y << std::setw (10) << back.m_y << std::setw (10) << pos.m_y
      << std::endl;
  out << std::setprecision (2) << std::setw (10) << right.m_z << std::setw (10)
      << up.m_z << std::setw (10) << back.m_z << std::setw (10) << pos.m_z
      << std::endl;
  out << std::setprecision (2) << std::setw (10) << 0.0f << std::setw (10)
      << 0.0f << std::setw (10) << 0.0f << std::setw (10) << 1.0f << std::endl;
  return out;
}

bool
operator== (const Transform& t1, const Transform& t2)
{
  return t1.getPosition () == t2.getPosition () &&
         t1.getRight () == t2.getRight () && t1.getUp () == t2.getUp () &&
         t1.getBack () == t2.getBack ();
}

// Write your definitions of the remaining functions below this line.

void
Transform::moveRight (float distance)
{
  m_position += m_rotScale.getRight () * distance;
}

void
Transform::moveUp (float distance)
{
  m_position += m_rotScale.getUp () * distance;
}

void
Transform::moveBack (float distance)
{
  m_position += m_rotScale.getBack () * distance;
}

void
Transform::moveLocal (float distance, const Vector3& localDirection)
{
  m_position += m_rotScale.transform (localDirection * distance);
}

void
Transform::moveWorld (float distance, const Vector3& worldDirection)
{
  m_position += worldDirection * distance;
}

void
Transform::pitch (float angleDegrees)
{
  Matrix3 rot;
  rot.setToRotationX (angleDegrees);
  m_rotScale *= rot;
}

void
Transform::yaw (float angleDegrees)
{
  Matrix3 rot;
  rot.setToRotationY (angleDegrees);
  m_rotScale *= rot;
}

void
Transform::roll (float angleDegrees)
{
  Matrix3 rot;
  rot.setToRotationZ (angleDegrees);
  m_rotScale *= rot;
}

void
Transform::rotateLocal (float angleDegrees, const Vector3& axis)
{
  Matrix3 rot;
  rot.setFromAngleAxis (angleDegrees, axis);
  m_rotScale *= rot;
}

void
Transform::alignWithWorldY ()
{
  Vector3 back = m_rotScale.getBack ();
  Vector3 worldY (0.0f, 1.0f, 0.0f);
  if (std::abs (back.dot (worldY)) > 0.999f)
  {
    back.set (0.0f, 0.0f, 1.0f);
  }
  else
  {
    back.m_y = 0.0f;
    back.normalize ();
  }
  m_rotScale = Matrix3 (worldY, back, true);
}

void
Transform::rotateWorld (float angleDegrees, const Vector3& axis)
{
  Matrix3 rot;
  rot.setFromAngleAxis (angleDegrees, axis);
  m_position = rot.transform (m_position);
  m_rotScale = rot * m_rotScale;
}

void
Transform::scaleLocal (float scale)
{
  scaleLocal (scale, scale, scale);
}

void
Transform::scaleLocal (float scaleX, float scaleY, float scaleZ)
{
  Matrix3 sc;
  sc.setToScale (scaleX, scaleY, scaleZ);
  m_rotScale *= sc;
}

void
Transform::scaleWorld (float scale)
{
  scaleWorld (scale, scale, scale);
}

void
Transform::scaleWorld (float scaleX, float scaleY, float scaleZ)
{
  Matrix3 sc;
  sc.setToScale (scaleX, scaleY, scaleZ);
  m_rotScale = sc * m_rotScale;
  m_position.m_x *= scaleX;
  m_position.m_y *= scaleY;
  m_position.m_z *= scaleZ;
}

void
Transform::shearLocalXByYz (float shearY, float shearZ)
{
  Matrix3 sh;
  sh.setToShearXByYz (shearY, shearZ);
  m_rotScale *= sh;
}

void
Transform::shearLocalYByXz (float shearX, float shearZ)
{
  Matrix3 sh;
  sh.setToShearYByXz (shearX, shearZ);
  m_rotScale *= sh;
}

void
Transform::shearLocalZByXy (float shearX, float shearY)
{
  Matrix3 sh;
  sh.setToShearZByXy (shearX, shearY);
  m_rotScale *= sh;
}

void
Transform::invertRt ()
{
  m_rotScale.invertRotation ();
  m_position = m_rotScale.transform (-m_position);
}

void
Transform::combine (const Transform& t)
{
  m_position = m_rotScale.transform (t.getPosition ()) + m_position;
  m_rotScale = m_rotScale * t.getOrientation ();
}

Transform
operator* (const Transform& t1, const Transform& t2)
{
  return Transform (t1.getOrientation () * t2.getOrientation (),
                    t1.getOrientation ().transform (t2.getPosition ()) +
                      t1.getPosition ());
}