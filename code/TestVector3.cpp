/// \file TestVector3.cpp
/// \brief A collection of Catch2 unit tests for the Vector3 class.
/// \author Chad Hogg and Sohil Ramani
/// \version A04

#include <sstream>

#include "Vector3.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

// Catch2 v1/v2 exposed Approx in the global namespace; v3 moved it under
//   Catch::. Bring it back into scope here so the (unchanged) test bodies
//   below can keep using the bare "Approx" name.
using Catch::Approx;

// Note: I included just a few representative / unusually tricky test cases here.  You should write the others, for every function declared in Vector3.hpp.

SCENARIO ("Vector3 constructors.", "[Vector3][A04]")
{
  GIVEN ("Nothing at all.")
  {
    WHEN ("I use the default Vector3 constructor.")
    {
      Vector3 v;
      THEN ("All components should be 0.0f.")
      {
        REQUIRE (0.0f == Approx (v.m_x));
        REQUIRE (0.0f == Approx (v.m_y));
        REQUIRE (0.0f == Approx (v.m_z));
      }
    }

    WHEN ("I pass 5.3f to the constructor with one parameter.")
    {
      Vector3 v (5.3f);
      THEN ("All components should be 5.3f.")
      {
        REQUIRE (5.3f == Approx (v.m_x));
        REQUIRE (5.3f == Approx (v.m_y));
        REQUIRE (5.3f == Approx (v.m_z));
      }
    }

    WHEN (
      "I pass 3.4f, 9.1f, and -2.4f to the constructor with three parameters.")
    {
      Vector3 v (3.4f, 9.1f, -2.4f);
      THEN ("The components should be 3.4f, 9.1f, and -2.4f respectively.")
      {
        REQUIRE (3.4f == Approx (v.m_x));
        REQUIRE (9.1f == Approx (v.m_y));
        REQUIRE (-2.4f == Approx (v.m_z));
      }
    }
  }
}

// ... lots of missing functions ...
SCENARIO ("Vector3 set one value.", "[Vector3][A04]")
{
  GIVEN ("A vector.")
  {
    Vector3 v;

    WHEN ("I set all components to 7.5.")
    {
      v.set (7.5f);

      THEN ("All components should equal 7.5.")
      {
        REQUIRE (7.5f == Approx (v.m_x));
        REQUIRE (7.5f == Approx (v.m_y));
        REQUIRE (7.5f == Approx (v.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 set three values.", "[Vector3][A04]")
{
  GIVEN ("A vector.")
  {
    Vector3 v;

    WHEN ("I set all components individually.")
    {
      v.set (1.0f, -2.0f, 3.5f);

      THEN ("The components should match.")
      {
        REQUIRE (1.0f == Approx (v.m_x));
        REQUIRE (-2.0f == Approx (v.m_y));
        REQUIRE (3.5f == Approx (v.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 negate.", "[Vector3][A04]")
{
  GIVEN ("A vector initialized to (1, -2, 3).")
  {
    Vector3 v (1.0f, -2.0f, 3.0f);

    WHEN ("I negate it.")
    {
      v.negate ();

      THEN ("All signs should be reversed.")
      {
        REQUIRE (-1.0f == Approx (v.m_x));
        REQUIRE (2.0f == Approx (v.m_y));
        REQUIRE (-3.0f == Approx (v.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 dot product.", "[Vector3][A04]")
{
  GIVEN (
    "Two vectors initialized to (1.1f, 2.2f, 3.3f) and (0.1f, -2.0f, 8.0f).")
  {
    Vector3 v1 (1.1f, 2.2f, 3.3f);
    Vector3 v2 (0.1f, -2.0f, 8.0f);
    WHEN ("I find the dot product of the vectors.")
    {
      float dot = v1.dot (v2);
      THEN ("The dot product should be the sum of the element-wise products.")
      {
        // Source: typed "dot product of (1.1, 2.2, 3.3) and (0.1, -2.0, 8.0)" into Wolfram Alpha
        REQUIRE (22.11f == Approx (dot));
      }
    }
  }
}

// ... lots of missing functions ...
SCENARIO ("Vector3 angleBetween.", "[Vector3][A04]")
{
  GIVEN ("Two perpendicular vectors.")
  {
    Vector3 v1 (1.0f, 0.0f, 0.0f);
    Vector3 v2 (0.0f, 1.0f, 0.0f);

    WHEN ("I compute the angle between them.")
    {
      float angle = v1.angleBetween (v2);

      THEN ("The angle should be pi/2.")
      {
        REQUIRE (1.570796f == Approx (angle));
      }
    }
  }
}
SCENARIO ("Vector3 cross product.", "[Vector3][A04]")
{
  GIVEN ("The x and y basis vectors.")
  {
    Vector3 x (1.0f, 0.0f, 0.0f);
    Vector3 y (0.0f, 1.0f, 0.0f);

    WHEN ("I compute their cross product.")
    {
      Vector3 z = x.cross (y);

      THEN ("The result should be the z basis vector.")
      {
        REQUIRE (0.0f == Approx (z.m_x));
        REQUIRE (0.0f == Approx (z.m_y));
        REQUIRE (1.0f == Approx (z.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 length.", "[Vector3][A04]")
{
  GIVEN ("A vector (3,4,12).")
  {
    Vector3 v (3.0f, 4.0f, 12.0f);

    WHEN ("I compute its length.")
    {
      float len = v.length ();

      THEN ("The length should be 13.")
      {
        REQUIRE (13.0f == Approx (len));
      }
    }
  }
}
SCENARIO ("Vector3 normalize.", "[Vector3][A04]")
{
  GIVEN ("A vector (3,4,0).")
  {
    Vector3 v (3.0f, 4.0f, 0.0f);

    WHEN ("I normalize it.")
    {
      v.normalize ();

      THEN ("Its length should become 1.")
      {
        REQUIRE (1.0f == Approx (v.length ()));
      }
    }
  }
}

SCENARIO ("Vector3 operator+=.", "[Vector3][A04]")
{
  GIVEN ("Two vectors.")
  {
    Vector3 v1 (1.0f, 2.0f, 3.0f);
    Vector3 v2 (4.0f, 5.0f, 6.0f);

    WHEN ("I add one into the other.")
    {
      Vector3& result = (v1 += v2);

      THEN ("The sum should be correct.")
      {
        REQUIRE (5.0f == Approx (v1.m_x));
        REQUIRE (7.0f == Approx (v1.m_y));
        REQUIRE (9.0f == Approx (v1.m_z));
      }

      THEN ("The original object should be returned.")
      {
        REQUIRE (&v1 == &result);
      }
    }
  }
}
SCENARIO ("Vector3 operator+.", "[Vector3][A04]")
{
  GIVEN ("Two vectors.")
  {
    Vector3 v1 (1.0f, 2.0f, 3.0f);
    Vector3 v2 (4.0f, 5.0f, 6.0f);

    WHEN ("I add them.")
    {
      Vector3 result = v1 + v2;

      THEN ("The sum should be correct.")
      {
        REQUIRE (5.0f == Approx (result.m_x));
        REQUIRE (7.0f == Approx (result.m_y));
        REQUIRE (9.0f == Approx (result.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 operator- binary.", "[Vector3][A04]")
{
  GIVEN ("Two vectors.")
  {
    Vector3 v1 (5.0f, 7.0f, 9.0f);
    Vector3 v2 (1.0f, 2.0f, 3.0f);

    WHEN ("I subtract them.")
    {
      Vector3 result = v1 - v2;

      THEN ("The difference should be correct.")
      {
        REQUIRE (4.0f == Approx (result.m_x));
        REQUIRE (5.0f == Approx (result.m_y));
        REQUIRE (6.0f == Approx (result.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 negate with minus.", "[Vector3][A04]")
{
  GIVEN ("A vector.")
  {
    Vector3 v (1.0f, -2.0f, 3.0f);

    WHEN ("I negate it with minus.")
    {
      Vector3 result = -v;

      THEN ("All signs should flip.")
      {
        REQUIRE (-1.0f == Approx (result.m_x));
        REQUIRE (2.0f == Approx (result.m_y));
        REQUIRE (-3.0f == Approx (result.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 scalar multiplication.", "[Vector3][A04]")
{
  GIVEN ("A vector.")
  {
    Vector3 v (1.0f, 2.0f, 3.0f);

    WHEN ("I multiply by 2.")
    {
      Vector3 result = v * 2.0f;

      THEN ("Each component should double.")
      {
        REQUIRE (2.0f == Approx (result.m_x));
        REQUIRE (4.0f == Approx (result.m_y));
        REQUIRE (6.0f == Approx (result.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 scalar division.", "[Vector3][A04]")
{
  GIVEN ("A vector.")
  {
    Vector3 v (2.0f, 4.0f, 6.0f);

    WHEN ("I divide by 2.")
    {
      Vector3 result = v / 2.0f;

      THEN ("Each component should halve.")
      {
        REQUIRE (1.0f == Approx (result.m_x));
        REQUIRE (2.0f == Approx (result.m_y));
        REQUIRE (3.0f == Approx (result.m_z));
      }
    }
  }
}
SCENARIO ("Vector3 stream insertion.", "[Vector3][A04]")
{
  GIVEN ("A vector initialized with (4.3, 102345, and -1.2).")
  {
    Vector3 v (4.3f, 102345.0f, -1.2f);
    WHEN ("I insert it into an output stream.")
    {
      std::stringstream out;
      std::ostream& r = out << v;
      THEN (
        "It should have included each component with a precision of 2 and "
        "field width of 10.")
      {
        REQUIRE ("      4.30 102345.00     -1.20" == out.str ());
      }
      THEN ("The original stream should have been returned.")
      {
        REQUIRE (&out == &r);
      }
    }
  }
}

SCENARIO ("Vector3 equality.", "[Vector3][A04]")
{
  GIVEN ("A vector initialized with (1.2, 3.4, and 0.1).")
  {
    Vector3 v1 (1.2f, 3.4f, 0.1f);
    WHEN (
      "I compare with a vector initialized with (1.2, 3.4, and 0.1000000001).")
    {
      Vector3 v2 (1.2f, 3.4f, 0.1000000001f);
      bool equal = v1 == v2;
      THEN ("They should be equal.")
      {
        REQUIRE (true == equal);
      }
    }
    WHEN ("I compare with a vector initialized with (1.2, 3.4, and 0.101).")
    {
      Vector3 v3 (1.2f, 3.4f, 0.101f);
      bool equal = v1 == v3;
      THEN ("They should not be equal.")
      {
        REQUIRE (false == equal);
      }
    }
  }
}
