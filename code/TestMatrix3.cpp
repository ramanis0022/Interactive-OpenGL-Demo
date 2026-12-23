/// \file TestMatrix3.cpp
/// \brief A collection of Catch2 unit tests for the Matrix3 class.
/// \author Chad Hogg and Sohil Ramani
/// \version A05

// For M_PI, sin, cos, etc., which you will want for your rotation tests.
#include <cmath>

#include "Matrix3.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

// Catch2 v1/v2 exposed Approx in the global namespace; v3 moved it under
//   Catch::. Bring it back into scope here so the test bodies below can use
//   the bare "Approx" name.
using Catch::Approx;

// Note: I have written tests for the simple functions, whose tests are mostly
//   bookkeeping.  You need to write tests for the functions whose math is
//   more interesting.  Each place where tests are missing is marked with a
//   "TODO" comment saying which functions still need them.

SCENARIO ("Matrix3 constructors.", "[Matrix3][A05]")
{
  GIVEN ("Nothing at all.")
  {
    WHEN ("I use the default Matrix3 constructor.")
    {
      Matrix3 m;
      THEN ("I should get the identity matrix.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }

    WHEN ("I pass 2, -1, 0, 5, 3, 8, -4, 6, 7 to the 9-parameter constructor.")
    {
      Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
      THEN ("Each group of three parameters should have become one column.")
      {
        REQUIRE (Vector3 (2.0f, -1.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (5.0f, 3.0f, 8.0f) == m.getUp ());
        REQUIRE (Vector3 (-4.0f, 6.0f, 7.0f) == m.getBack ());
      }
    }

    WHEN (
      "I pass (3, 1, 4), (1, 5, 9), and (2, 6, 5) to the 3-vector constructor.")
    {
      Matrix3 m (Vector3 (3.0f, 1.0f, 4.0f), Vector3 (1.0f, 5.0f, 9.0f),
                 Vector3 (2.0f, 6.0f, 5.0f));
      THEN ("The three vectors should have become the three columns.")
      {
        REQUIRE (Vector3 (3.0f, 1.0f, 4.0f) == m.getRight ());
        REQUIRE (Vector3 (1.0f, 5.0f, 9.0f) == m.getUp ());
        REQUIRE (Vector3 (2.0f, 6.0f, 5.0f) == m.getBack ());
      }
    }
  }
}

// TODO: Write tests for the 2-vector constructor, both with and without
//   makeOrthonormal.
SCENARIO ("Matrix3 2-vector constructor.", "[Matrix3][A05]")
{
  GIVEN ("An up vector (0, 3, 0) and a back vector (0, 0, 2).")
  {
    Vector3 up (0.0f, 3.0f, 0.0f);
    Vector3 back (0.0f, 0.0f, 2.0f);

    WHEN ("I construct a Matrix3 with makeOrthonormal = false.")
    {
      Matrix3 m (up, back, false);
      THEN (
        "Right should be cross(up, back), and up and back should be stored "
        "directly.")
      {
        REQUIRE (Vector3 (6.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 3.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 2.0f) == m.getBack ());
      }
    }

    WHEN ("I construct a Matrix3 with makeOrthonormal = true.")
    {
      Matrix3 m (up, back, true);
      THEN (
        "The resulting matrix columns should be orthonormalized unit vectors.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }

  GIVEN ("A non-orthogonal pair of up (0, 2, 2) and back (0, 0, 5) vectors.")
  {
    Vector3 up (0.0f, 2.0f, 2.0f);
    Vector3 back (0.0f, 0.0f, 5.0f);

    WHEN ("I construct a Matrix3 with makeOrthonormal = true.")
    {
      Matrix3 m (up, back, true);
      THEN (
        "The resulting matrix should be orthonormalized using Gram-Schmidt.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }
}

SCENARIO ("Matrix3 setToIdentity and setToZero.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I call setToIdentity () on it.")
    {
      m.setToIdentity ();
      THEN ("It should be the identity matrix.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I call setToZero () on it.")
    {
      m.setToZero ();
      THEN ("Every element should be 0.")
      {
        REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getBack ());
      }
    }
  }
}

SCENARIO ("Matrix3 data function.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I get a non-const data pointer from it.")
    {
      float* d = m.data ();
      THEN ("It should point at the elements, one column after another.")
      {
        REQUIRE (2.0f == Approx (d[0]));
        REQUIRE (-1.0f == Approx (d[1]));
        REQUIRE (0.0f == Approx (d[2]));
        REQUIRE (5.0f == Approx (d[3]));
        REQUIRE (3.0f == Approx (d[4]));
        REQUIRE (8.0f == Approx (d[5]));
        REQUIRE (-4.0f == Approx (d[6]));
        REQUIRE (6.0f == Approx (d[7]));
        REQUIRE (7.0f == Approx (d[8]));
      }
      AND_WHEN ("I write through that pointer.")
      {
        d[4] = 11.0f;
        THEN ("The matrix itself should change.")
        {
          REQUIRE (Vector3 (5.0f, 11.0f, 8.0f) == m.getUp ());
        }
      }
    }
    WHEN ("I get a const data pointer from a const reference to it.")
    {
      const Matrix3& c = m;
      const float* d = c.data ();
      THEN ("It should point at the elements, one column after another.")
      {
        REQUIRE (2.0f == Approx (d[0]));
        REQUIRE (-1.0f == Approx (d[1]));
        REQUIRE (0.0f == Approx (d[2]));
        REQUIRE (5.0f == Approx (d[3]));
        REQUIRE (3.0f == Approx (d[4]));
        REQUIRE (8.0f == Approx (d[5]));
        REQUIRE (-4.0f == Approx (d[6]));
        REQUIRE (6.0f == Approx (d[7]));
        REQUIRE (7.0f == Approx (d[8]));
      }
    }
  }
}

SCENARIO ("Matrix3 setters and getters.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I set right to (1, 1, 2), up to (3, 5, 8), and back to (-1, 3, 4).")
    {
      m.setRight (Vector3 (1.0f, 1.0f, 2.0f));
      m.setUp (Vector3 (3.0f, 5.0f, 8.0f));
      m.setBack (Vector3 (-1.0f, 3.0f, 4.0f));
      THEN ("The getters should return those vectors.")
      {
        REQUIRE (Vector3 (1.0f, 1.0f, 2.0f) == m.getRight ());
        REQUIRE (Vector3 (3.0f, 5.0f, 8.0f) == m.getUp ());
        REQUIRE (Vector3 (-1.0f, 3.0f, 4.0f) == m.getBack ());
      }
      THEN ("Forward should be the opposite of back.")
      {
        REQUIRE (Vector3 (1.0f, -3.0f, -4.0f) == m.getForward ());
      }
    }
    WHEN ("I set forward to (0, 2, -9).")
    {
      m.setForward (Vector3 (0.0f, 2.0f, -9.0f));
      THEN (
        "Back should become the opposite of that, and the other columns should "
        "not change.")
      {
        REQUIRE (Vector3 (2.0f, -1.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (5.0f, 3.0f, 8.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, -2.0f, 9.0f) == m.getBack ());
        REQUIRE (Vector3 (0.0f, 2.0f, -9.0f) == m.getForward ());
      }
    }
  }
}

// TODO: Write tests for invertRotation, invert, and determinant.
SCENARIO ("Matrix3 determinant, invert, and invertRotation.", "[Matrix3][A05]")
{
  GIVEN ("A general invertible matrix A = [[1, 0, 2], [2, -1, 3], [4, 1, 8]].")
  {
    // Columns: R = (1, 2, 4), U = (0, -1, 1), B = (2, 3, 8)
    Matrix3 a (1.0f, 2.0f, 4.0f, 0.0f, -1.0f, 1.0f, 2.0f, 3.0f, 8.0f);

    WHEN ("I calculate its determinant.")
    {
      float det = a.determinant ();
      THEN ("The determinant should equal 1.0.")
      {
        REQUIRE (det == Approx (1.0f));
      }
    }

    WHEN ("I invert matrix A.")
    {
      a.invert ();
      THEN (
        "The matrix should equal A^-1 = [[-11, 2, 2], [-4, 0, 1], [6, -1, -1]] "
        "transposed column-wise.")
      {
        REQUIRE (Vector3 (-11.0f, -4.0f, 6.0f) == a.getRight ());
        REQUIRE (Vector3 (2.0f, 0.0f, -1.0f) == a.getUp ());
        REQUIRE (Vector3 (2.0f, 1.0f, -1.0f) == a.getBack ());
      }
    }
  }

  GIVEN ("A rotation matrix R representing a 90 degree rotation around Z.")
  {
    Matrix3 r;
    r.setToRotationZ (90.0f);

    WHEN ("I call invertRotation on R.")
    {
      r.invertRotation ();
      THEN ("It should equal a -90 degree rotation around Z.")
      {
        Matrix3 expected;
        expected.setToRotationZ (-90.0f);
        REQUIRE (expected == r);
      }
    }
  }
}

SCENARIO ("Matrix3 transpose and negate.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I transpose it.")
    {
      m.transpose ();
      THEN ("Its columns should contain what its rows previously did.")
      {
        REQUIRE (Vector3 (2.0f, 5.0f, -4.0f) == m.getRight ());
        REQUIRE (Vector3 (-1.0f, 3.0f, 6.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 8.0f, 7.0f) == m.getBack ());
      }
    }
    WHEN ("I negate it.")
    {
      m.negate ();
      THEN ("Every element should have been negated.")
      {
        REQUIRE (Vector3 (-2.0f, 1.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (-5.0f, -3.0f, -8.0f) == m.getUp ());
        REQUIRE (Vector3 (4.0f, -6.0f, -7.0f) == m.getBack ());
      }
    }
  }
}

// TODO: Write tests for orthonormalize.
SCENARIO ("Matrix3 orthonormalize.", "[Matrix3][A05]")
{
  GIVEN ("A matrix with non-orthonormal column vectors.")
  {
    Matrix3 m (2.0f, 0.0f, 0.0f, 1.0f, 3.0f, 0.0f, 0.0f, 0.0f, 4.0f);

    WHEN ("I orthonormalize the matrix.")
    {
      m.orthonormalize ();
      THEN ("The resulting columns should be orthonormalized unit vectors.")
      {
        float invSqrt10 = 1.0f / std::sqrt (10.0f);
        REQUIRE (Vector3 (3.0f * invSqrt10, -1.0f * invSqrt10, 0.0f) ==
                 m.getRight ());
        REQUIRE (Vector3 (1.0f * invSqrt10, 3.0f * invSqrt10, 0.0f) ==
                 m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }
}

SCENARIO ("Matrix3 scale and shear matrices.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I set it to a uniform scale by 2.5.")
    {
      m.setToScale (2.5f);
      THEN ("It should have 2.5 along the diagonal and 0 elsewhere.")
      {
        REQUIRE (Vector3 (2.5f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 2.5f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 2.5f) == m.getBack ());
      }
    }
    WHEN ("I set it to a non-uniform scale by 0.5, 7, and -1.")
    {
      m.setToScale (0.5f, 7.0f, -1.0f);
      THEN ("It should have those factors along the diagonal and 0 elsewhere.")
      {
        REQUIRE (Vector3 (0.5f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 7.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, -1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of X by 2Y and -3Z.")
    {
      m.setToShearXByYz (2.0f, -3.0f);
      THEN (
        "It should be the identity, except for those factors in the first row.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (2.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (-3.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of Y by 5X and 0.5Z.")
    {
      m.setToShearYByXz (5.0f, 0.5f);
      THEN (
        "It should be the identity, except for those factors in the second "
        "row.")
      {
        REQUIRE (Vector3 (1.0f, 5.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.5f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of Z by -2X and 4Y.")
    {
      m.setToShearZByXy (-2.0f, 4.0f);
      THEN (
        "It should be the identity, except for those factors in the third row.")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, -2.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 4.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }
}

// TODO: Write tests for setToRotationX, setToRotationY, setToRotationZ, and
//   setFromAngleAxis.
//
// TODO: Write tests for transform.
SCENARIO ("Matrix3 rotation transformations.", "[Matrix3][A05]")
{
  GIVEN ("A default Matrix3.")
  {
    Matrix3 m;

    WHEN ("I set rotation around the X-axis by 90 degrees.")
    {
      m.setToRotationX (90.0f);
      THEN ("Right = (1, 0, 0), Up = (0, 0, 1), Back = (0, -1, 0).")
      {
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, -1.0f, 0.0f) == m.getBack ());
      }
    }

    WHEN ("I set rotation around the Y-axis by 90 degrees.")
    {
      m.setToRotationY (90.0f);
      THEN ("Right = (0, 0, -1), Up = (0, 1, 0), Back = (1, 0, 0).")
      {
        REQUIRE (Vector3 (0.0f, 0.0f, -1.0f) == m.getRight ());
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getBack ());
      }
    }

    WHEN ("I set rotation around the Z-axis by 90 degrees.")
    {
      m.setToRotationZ (90.0f);
      THEN ("Right = (0, 1, 0), Up = (-1, 0, 0), Back = (0, 0, 1).")
      {
        REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getRight ());
        REQUIRE (Vector3 (-1.0f, 0.0f, 0.0f) == m.getUp ());
        REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }

    WHEN (
      "I set rotation around axis (0, 1, 0) by 90 degrees using "
      "setFromAngleAxis.")
    {
      m.setFromAngleAxis (90.0f, Vector3 (0.0f, 1.0f, 0.0f));
      THEN ("It should match setToRotationY (90.0f).")
      {
        Matrix3 expectedY;
        expectedY.setToRotationY (90.0f);
        REQUIRE (expectedY == m);
      }
    }
  }
}

SCENARIO ("Matrix3 transform vector.", "[Matrix3][A05]")
{
  GIVEN ("A rotation matrix R (90 degrees around Z) and vector V = (1, 2, 3).")
  {
    Matrix3 r;
    r.setToRotationZ (90.0f);
    Vector3 v (1.0f, 2.0f, 3.0f);

    WHEN ("I transform vector V using matrix R.")
    {
      Vector3 result = r.transform (v);
      THEN ("The result should be R * V = (-2, 1, 3).")
      {
        REQUIRE (Vector3 (-2.0f, 1.0f, 3.0f) == result);
      }
    }
  }
}

SCENARIO ("Matrix3 element-wise arithmetic.", "[Matrix3][A05]")
{
  GIVEN (
    "Matrix A initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7) and matrix B "
    "initialized to (1, 0, 3, -2, 4, 1, 0, 5, -6).")
  {
    Matrix3 a (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    Matrix3 b (1.0f, 0.0f, 3.0f, -2.0f, 4.0f, 1.0f, 0.0f, 5.0f, -6.0f);
    WHEN ("I calculate A += B.")
    {
      Matrix3& r = (a += b);
      THEN ("A should now be the element-wise sum.")
      {
        REQUIRE (Vector3 (3.0f, -1.0f, 3.0f) == a.getRight ());
        REQUIRE (Vector3 (3.0f, 7.0f, 9.0f) == a.getUp ());
        REQUIRE (Vector3 (-4.0f, 11.0f, 1.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.")
      {
        REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A -= B.")
    {
      Matrix3& r = (a -= b);
      THEN ("A should now be the element-wise difference.")
      {
        REQUIRE (Vector3 (1.0f, -1.0f, -3.0f) == a.getRight ());
        REQUIRE (Vector3 (7.0f, -1.0f, 7.0f) == a.getUp ());
        REQUIRE (Vector3 (-4.0f, 1.0f, 13.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.")
      {
        REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A *= 3.")
    {
      Matrix3& r = (a *= 3.0f);
      THEN ("Every element of A should have been multiplied by 3.")
      {
        REQUIRE (Vector3 (6.0f, -3.0f, 0.0f) == a.getRight ());
        REQUIRE (Vector3 (15.0f, 9.0f, 24.0f) == a.getUp ());
        REQUIRE (Vector3 (-12.0f, 18.0f, 21.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.")
      {
        REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A + B.")
    {
      Matrix3 r = a + b;
      THEN ("The result should be the element-wise sum.")
      {
        REQUIRE (Vector3 (3.0f, -1.0f, 3.0f) == r.getRight ());
        REQUIRE (Vector3 (3.0f, 7.0f, 9.0f) == r.getUp ());
        REQUIRE (Vector3 (-4.0f, 11.0f, 1.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate A - B.")
    {
      Matrix3 r = a - b;
      THEN ("The result should be the element-wise difference.")
      {
        REQUIRE (Vector3 (1.0f, -1.0f, -3.0f) == r.getRight ());
        REQUIRE (Vector3 (7.0f, -1.0f, 7.0f) == r.getUp ());
        REQUIRE (Vector3 (-4.0f, 1.0f, 13.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate -A.")
    {
      Matrix3 r = -a;
      THEN ("The result should have every element negated.")
      {
        REQUIRE (Vector3 (-2.0f, 1.0f, 0.0f) == r.getRight ());
        REQUIRE (Vector3 (-5.0f, -3.0f, -8.0f) == r.getUp ());
        REQUIRE (Vector3 (4.0f, -6.0f, -7.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate A * -2.")
    {
      Matrix3 r = a * -2.0f;
      THEN ("The result should have every element multiplied by -2.")
      {
        REQUIRE (Vector3 (-4.0f, 2.0f, 0.0f) == r.getRight ());
        REQUIRE (Vector3 (-10.0f, -6.0f, -16.0f) == r.getUp ());
        REQUIRE (Vector3 (8.0f, -12.0f, -14.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate 0.5 * A.")
    {
      Matrix3 r = 0.5f * a;
      THEN ("The result should have every element multiplied by 0.5.")
      {
        REQUIRE (Vector3 (1.0f, -0.5f, 0.0f) == r.getRight ());
        REQUIRE (Vector3 (2.5f, 1.5f, 4.0f) == r.getUp ());
        REQUIRE (Vector3 (-2.0f, 3.0f, 3.5f) == r.getBack ());
      }
    }
  }
}

// TODO: Write tests for matrix multiplication: operator*= with a matrix,
//   operator* with two matrices, and operator* with a matrix and a vector.
SCENARIO ("Matrix3 matrix multiplication.", "[Matrix3][A05]")
{
  GIVEN (
    "Matrix A = [[1, 2, 3], [4, 5, 6], [7, 8, 9]] and Matrix B = [[9, 8, 7], "
    "[6, 5, 4], [3, 2, 1]].")
  {
    Matrix3 a (1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f);
    Matrix3 b (9.0f, 6.0f, 3.0f, 8.0f, 5.0f, 2.0f, 7.0f, 4.0f, 1.0f);

    WHEN ("I calculate A * B.")
    {
      Matrix3 r = a * b;
      THEN ("The result should match the algebraic matrix product.")
      {
        REQUIRE (Vector3 (30.0f, 84.0f, 138.0f) == r.getRight ());
        REQUIRE (Vector3 (24.0f, 69.0f, 114.0f) == r.getUp ());
        REQUIRE (Vector3 (18.0f, 54.0f, 90.0f) == r.getBack ());
      }
    }

    WHEN ("I calculate A *= B.")
    {
      Matrix3& ref = (a *= b);
      THEN ("A should become the matrix product.")
      {
        REQUIRE (Vector3 (30.0f, 84.0f, 138.0f) == a.getRight ());
        REQUIRE (Vector3 (24.0f, 69.0f, 114.0f) == a.getUp ());
        REQUIRE (Vector3 (18.0f, 54.0f, 90.0f) == a.getBack ());
      }
      THEN ("The return value should be reference to A.")
      {
        REQUIRE (&a == &ref);
      }
    }

    WHEN ("I calculate A * Vector V=(1, 2, 3).")
    {
      Vector3 v (1.0f, 2.0f, 3.0f);
      Vector3 r = a * v;
      THEN ("The result should equal a.transform(v).")
      {
        REQUIRE (Vector3 (14.0f, 32.0f, 50.0f) == r);
      }
    }
  }
}

// operator<< is provided to you in the assignment writeup rather than written
//   by you, so you do not need to test it.

SCENARIO ("Matrix3 equality.", "[Matrix3][A05]")
{
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).")
  {
    Matrix3 m1 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I compare it with a matrix whose last element is 7.000001 instead.")
    {
      // 7.000001f is not exactly 7.0f, but is within the 0.00001f tolerance.
      Matrix3 m2 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.000001f);
      THEN ("They should be equal.")
      {
        REQUIRE (true == (m1 == m2));
      }
    }
    WHEN ("I compare it with a matrix whose last element is 7.01 instead.")
    {
      Matrix3 m3 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.01f);
      THEN ("They should not be equal.")
      {
        REQUIRE (false == (m1 == m3));
      }
    }
  }
}
