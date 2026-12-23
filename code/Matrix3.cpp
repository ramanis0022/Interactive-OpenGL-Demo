/// \file Matrix3.cpp
/// \brief Implementation of Matrix3
/// \author Sohil Ramani
/// \version A05

#include "Matrix3.hpp"

#include <cmath>
#include <iomanip>

Matrix3::Matrix3 ()
  : m_right (1.0f, 0.0f, 0.0f)
  , m_up (0.0f, 1.0f, 0.0f)
  , m_back (0.0f, 0.0f, 1.0f)
{
}

Matrix3::Matrix3 (float rx, float ry, float rz, float ux, float uy, float uz,
                  float bx, float by, float bz)
  : m_right (rx, ry, rz), m_up (ux, uy, uz), m_back (bx, by, bz)
{
}

Matrix3::Matrix3 (const Vector3& right, const Vector3& up, const Vector3& back)
  : m_right (right), m_up (up), m_back (back)
{
}

Matrix3::Matrix3 (const Vector3& up, const Vector3& back, bool makeOrthonormal)
  : m_right (up.cross (back)), m_up (up), m_back (back)
{
  if (makeOrthonormal)
  {
    orthonormalize ();
  }
}

Matrix3::~Matrix3 ()
{
}

void
Matrix3::setToIdentity ()
{
  m_right = Vector3 (1.0f, 0.0f, 0.0f);
  m_up = Vector3 (0.0f, 1.0f, 0.0f);
  m_back = Vector3 (0.0f, 0.0f, 1.0f);
}

void
Matrix3::setToZero ()
{
  m_right = Vector3 (0.0f, 0.0f, 0.0f);
  m_up = Vector3 (0.0f, 0.0f, 0.0f);
  m_back = Vector3 (0.0f, 0.0f, 0.0f);
}

float*
Matrix3::data ()
{
  return &m_right.m_x;
}

const float*
Matrix3::data () const
{
  return &m_right.m_x;
}

void
Matrix3::setRight (const Vector3& right)
{
  m_right = right;
}

Vector3
Matrix3::getRight () const
{
  return m_right;
}

void
Matrix3::setUp (const Vector3& up)
{
  m_up = up;
}

Vector3
Matrix3::getUp () const
{
  return m_up;
}

void
Matrix3::setBack (const Vector3& back)
{
  m_back = back;
}

Vector3
Matrix3::getBack () const
{
  return m_back;
}

void
Matrix3::setForward (const Vector3& forward)
{
  m_back = -forward;
}

Vector3
Matrix3::getForward () const
{
  return -m_back;
}

void
Matrix3::invertRotation ()
{
  transpose ();
}

void
Matrix3::invert ()
{
  float det = determinant ();

  float rx = (m_up.m_y * m_back.m_z - m_up.m_z * m_back.m_y) / det;
  float ry = (m_right.m_z * m_back.m_y - m_right.m_y * m_back.m_z) / det;
  float rz = (m_right.m_y * m_up.m_z - m_right.m_z * m_up.m_y) / det;

  float ux = (m_up.m_z * m_back.m_x - m_up.m_x * m_back.m_z) / det;
  float uy = (m_right.m_x * m_back.m_z - m_right.m_z * m_back.m_x) / det;
  float uz = (m_right.m_z * m_up.m_x - m_right.m_x * m_up.m_z) / det;

  float bx = (m_up.m_x * m_back.m_y - m_up.m_y * m_back.m_x) / det;
  float by = (m_right.m_y * m_back.m_x - m_right.m_x * m_back.m_y) / det;
  float bz = (m_right.m_x * m_up.m_y - m_right.m_y * m_up.m_x) / det;

  m_right = Vector3 (rx, ry, rz);
  m_up = Vector3 (ux, uy, uz);
  m_back = Vector3 (bx, by, bz);
}

float
Matrix3::determinant () const
{
  return m_right.m_x * (m_up.m_y * m_back.m_z - m_up.m_z * m_back.m_y) -
         m_up.m_x * (m_right.m_y * m_back.m_z - m_right.m_z * m_back.m_y) +
         m_back.m_x * (m_right.m_y * m_up.m_z - m_right.m_z * m_up.m_y);
}

void
Matrix3::transpose ()
{
  float ry = m_right.m_y;
  float rz = m_right.m_z;
  float uz = m_up.m_z;

  m_right.m_y = m_up.m_x;
  m_right.m_z = m_back.m_x;

  m_up.m_x = ry;
  m_up.m_z = m_back.m_y;

  m_back.m_x = rz;
  m_back.m_y = uz;
}

void
Matrix3::orthonormalize ()
{
  m_back.normalize ();
  m_right = m_up.cross (m_back);
  m_right.normalize ();
  m_up = m_back.cross (m_right);
  m_up.normalize ();
}

void
Matrix3::setToScale (float scale)
{
  setToScale (scale, scale, scale);
}

void
Matrix3::setToScale (float scaleX, float scaleY, float scaleZ)
{
  setToZero ();
  m_right.m_x = scaleX;
  m_up.m_y = scaleY;
  m_back.m_z = scaleZ;
}

void
Matrix3::setToShearXByYz (float shearY, float shearZ)
{
  setToIdentity ();
  m_up.m_x = shearY;
  m_back.m_x = shearZ;
}

void
Matrix3::setToShearYByXz (float shearX, float shearZ)
{
  setToIdentity ();
  m_right.m_y = shearX;
  m_back.m_y = shearZ;
}

void
Matrix3::setToShearZByXy (float shearX, float shearY)
{
  setToIdentity ();
  m_right.m_z = shearX;
  m_up.m_z = shearY;
}

void
Matrix3::setToRotationX (float angleDegrees)
{
  float rad = angleDegrees * static_cast<float> (M_PI) / 180.0f;
  float c = std::cos (rad);
  float s = std::sin (rad);

  m_right = Vector3 (1.0f, 0.0f, 0.0f);
  m_up = Vector3 (0.0f, c, s);
  m_back = Vector3 (0.0f, -s, c);
}

void
Matrix3::setToRotationY (float angleDegrees)
{
  float rad = angleDegrees * static_cast<float> (M_PI) / 180.0f;
  float c = std::cos (rad);
  float s = std::sin (rad);

  m_right = Vector3 (c, 0.0f, -s);
  m_up = Vector3 (0.0f, 1.0f, 0.0f);
  m_back = Vector3 (s, 0.0f, c);
}

void
Matrix3::setToRotationZ (float angleDegrees)
{
  float rad = angleDegrees * static_cast<float> (M_PI) / 180.0f;
  float c = std::cos (rad);
  float s = std::sin (rad);

  m_right = Vector3 (c, s, 0.0f);
  m_up = Vector3 (-s, c, 0.0f);
  m_back = Vector3 (0.0f, 0.0f, 1.0f);
}

void
Matrix3::setFromAngleAxis (float angleDegrees, const Vector3& axis)
{
  Vector3 a = axis;
  a.normalize ();

  float rad = angleDegrees * static_cast<float> (M_PI) / 180.0f;
  float c = std::cos (rad);
  float s = std::sin (rad);
  float omc = 1.0f - c;

  m_right = Vector3 (c + a.m_x * a.m_x * omc, a.m_x * a.m_y * omc + a.m_z * s,
                     a.m_x * a.m_z * omc - a.m_y * s);

  m_up = Vector3 (a.m_x * a.m_y * omc - a.m_z * s, c + a.m_y * a.m_y * omc,
                  a.m_y * a.m_z * omc + a.m_x * s);

  m_back = Vector3 (a.m_x * a.m_z * omc + a.m_y * s,
                    a.m_y * a.m_z * omc - a.m_x * s, c + a.m_z * a.m_z * omc);
}

void
Matrix3::negate ()
{
  m_right = -m_right;
  m_up = -m_up;
  m_back = -m_back;
}

Vector3
Matrix3::transform (const Vector3& v) const
{
  return *this * v;
}

Matrix3&
Matrix3::operator+= (const Matrix3& m)
{
  m_right += m.m_right;
  m_up += m.m_up;
  m_back += m.m_back;
  return *this;
}

Matrix3&
Matrix3::operator-= (const Matrix3& m)
{
  m_right -= m.m_right;
  m_up -= m.m_up;
  m_back -= m.m_back;
  return *this;
}

Matrix3&
Matrix3::operator*= (float scalar)
{
  m_right *= scalar;
  m_up *= scalar;
  m_back *= scalar;
  return *this;
}

Matrix3&
Matrix3::operator*= (const Matrix3& m)
{
  *this = *this * m;
  return *this;
}

Matrix3
operator+ (const Matrix3& m1, const Matrix3& m2)
{
  Matrix3 result = m1;
  result += m2;
  return result;
}

Matrix3
operator- (const Matrix3& m1, const Matrix3& m2)
{
  Matrix3 result = m1;
  result -= m2;
  return result;
}

Matrix3
operator- (const Matrix3& m)
{
  Matrix3 result = m;
  result.negate ();
  return result;
}

Matrix3
operator* (const Matrix3& m, float scalar)
{
  Matrix3 result = m;
  result *= scalar;
  return result;
}

Matrix3
operator* (float scalar, const Matrix3& m)
{
  return m * scalar;
}

Matrix3
operator* (const Matrix3& m1, const Matrix3& m2)
{
  return Matrix3 (m1 * m2.getRight (), m1 * m2.getUp (), m1 * m2.getBack ());
}

Vector3
operator* (const Matrix3& m, const Vector3& v)
{
  return m.getRight () * v.m_x + m.getUp () * v.m_y + m.getBack () * v.m_z;
}

std::ostream&
operator<< (std::ostream& out, const Matrix3& m)
{
  Vector3 right = m.getRight ();
  Vector3 up = m.getUp ();
  Vector3 back = m.getBack ();
  out << std::fixed;
  out << std::setprecision (2) << std::setw (10) << right.m_x << std::setw (10)
      << up.m_x << std::setw (10) << back.m_x << std::endl;
  out << std::setprecision (2) << std::setw (10) << right.m_y << std::setw (10)
      << up.m_y << std::setw (10) << back.m_y << std::endl;
  out << std::setprecision (2) << std::setw (10) << right.m_z << std::setw (10)
      << up.m_z << std::setw (10) << back.m_z << std::endl;
  return out;
}

bool
operator== (const Matrix3& m1, const Matrix3& m2)
{
  return (m1.getRight () == m2.getRight ()) && (m1.getUp () == m2.getUp ()) &&
         (m1.getBack () == m2.getBack ());
}
