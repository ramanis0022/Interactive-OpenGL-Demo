/// \file Matrix4.cpp
/// \brief Definitions of Matrix4 class member and associated global functions.
///
/// I have written the functions that are just bookkeeping for you.  Write
///   definitions of the three projection functions declared in Matrix4.hpp
///   at the bottom of this file.
/// \author Chad Hogg
/// \version A07

#include <cmath>
#include <iomanip>

#include "Matrix4.hpp"

Matrix4::Matrix4 ()
{
  setToIdentity ();
}

Matrix4::Matrix4 (const Vector4& right, const Vector4& up, const Vector4& back,
                  const Vector4& translation)
  : m_right (right), m_up (up), m_back (back), m_translation (translation)
{
}

Vector4
Matrix4::getRight () const
{
  return m_right;
}

Vector4
Matrix4::getUp () const
{
  return m_up;
}

Vector4
Matrix4::getBack () const
{
  return m_back;
}

Vector4
Matrix4::getTranslation () const
{
  return m_translation;
}

void
Matrix4::setToIdentity ()
{
  m_right = Vector4 (1.0f, 0.0f, 0.0f, 0.0f);
  m_up = Vector4 (0.0f, 1.0f, 0.0f, 0.0f);
  m_back = Vector4 (0.0f, 0.0f, 1.0f, 0.0f);
  m_translation = Vector4 (0.0f, 0.0f, 0.0f, 1.0f);
}

void
Matrix4::setToZero ()
{
  m_right = Vector4 (0.0f, 0.0f, 0.0f, 0.0f);
  m_up = Vector4 (0.0f, 0.0f, 0.0f, 0.0f);
  m_back = Vector4 (0.0f, 0.0f, 0.0f, 0.0f);
  m_translation = Vector4 (0.0f, 0.0f, 0.0f, 0.0f);
}

const float*
Matrix4::data () const
{
  return &m_right.m_x;
}

std::ostream&
operator<< (std::ostream& out, const Matrix4& m)
{
  const float* data = m.data ();
  out << std::fixed << std::setprecision (2) << std::setw (10) << data[0]
      << std::setw (10) << data[4] << std::setw (10) << data[8]
      << std::setw (10) << data[12] << std::endl
      << std::setw (10) << data[1] << std::setw (10) << data[5]
      << std::setw (10) << data[9] << std::setw (10) << data[13] << std::endl
      << std::setw (10) << data[2] << std::setw (10) << data[6]
      << std::setw (10) << data[10] << std::setw (10) << data[14] << std::endl
      << std::setw (10) << data[3] << std::setw (10) << data[7]
      << std::setw (10) << data[11] << std::setw (10) << data[15] << std::endl;
  return out;
}

bool
operator== (const Matrix4& m1, const Matrix4& m2)
{
  return m1.getRight () == m2.getRight () && m1.getUp () == m2.getUp () &&
         m1.getBack () == m2.getBack () &&
         m1.getTranslation () == m2.getTranslation ();
}

// Write your definitions of the remaining functions below this line.

void
Matrix4::setToPerspectiveProjection (double fovYDegrees, double aspectRatio,
                                     double nearPlaneZ, double farPlaneZ)
{
  double pi = acos (-1.0);
  double fovRad = fovYDegrees * pi / 180.0;
  double tanHalfFov = tan (fovRad / 2.0);
  double yScale = 1.0 / tanHalfFov;
  double xScale = 1.0 / (aspectRatio * tanHalfFov);
  double f_n = farPlaneZ - nearPlaneZ;

  m_right = Vector4 (static_cast<float> (xScale), 0.0f, 0.0f, 0.0f);
  m_up = Vector4 (0.0f, static_cast<float> (yScale), 0.0f, 0.0f);
  m_back = Vector4 (
    0.0f, 0.0f, static_cast<float> (-(farPlaneZ + nearPlaneZ) / f_n), -1.0f);
  m_translation =
    Vector4 (0.0f, 0.0f,
             static_cast<float> (-(2.0 * farPlaneZ * nearPlaneZ) / f_n), 0.0f);
}

void
Matrix4::setToPerspectiveProjection (double left, double right, double bottom,
                                     double top, double nearPlaneZ,
                                     double farPlaneZ)
{
  double twoNear = 2.0 * nearPlaneZ;
  double r_l = right - left;
  double t_b = top - bottom;
  double f_n = farPlaneZ - nearPlaneZ;

  m_right = Vector4 (static_cast<float> (twoNear / r_l), 0.0f, 0.0f, 0.0f);
  m_up = Vector4 (0.0f, static_cast<float> (twoNear / t_b), 0.0f, 0.0f);
  m_back =
    Vector4 (static_cast<float> ((right + left) / r_l),
             static_cast<float> ((top + bottom) / t_b),
             static_cast<float> (-(farPlaneZ + nearPlaneZ) / f_n), -1.0f);
  m_translation =
    Vector4 (0.0f, 0.0f,
             static_cast<float> (-(2.0 * farPlaneZ * nearPlaneZ) / f_n), 0.0f);
}

void
Matrix4::setToOrthographicProjection (double left, double right, double bottom,
                                      double top, double nearPlaneZ,
                                      double farPlaneZ)
{
  double r_l = right - left;
  double t_b = top - bottom;
  double f_n = farPlaneZ - nearPlaneZ;

  m_right = Vector4 (static_cast<float> (2.0 / r_l), 0.0f, 0.0f, 0.0f);
  m_up = Vector4 (0.0f, static_cast<float> (2.0 / t_b), 0.0f, 0.0f);
  m_back = Vector4 (0.0f, 0.0f, static_cast<float> (-2.0 / f_n), 0.0f);
  m_translation =
    Vector4 (static_cast<float> (-(right + left) / r_l),
             static_cast<float> (-(top + bottom) / t_b),
             static_cast<float> (-(farPlaneZ + nearPlaneZ) / f_n), 1.0f);
}
