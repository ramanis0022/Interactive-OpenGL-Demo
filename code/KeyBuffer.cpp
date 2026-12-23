/// \file KeyBuffer.cpp
/// \brief Implementation of KeyBuffer class.
/// \author Sohil Ramani
/// \version A04

#include "KeyBuffer.hpp"

KeyBuffer::KeyBuffer ()
{
  reset ();
}

void
KeyBuffer::setKeyDown (int key)
{
  if (key >= 0 && key <= GLFW_KEY_LAST)
  {
    keyIsPressed[key] = true;
  }
}

void
KeyBuffer::reset ()
{
  for (int key = 0; key <= GLFW_KEY_LAST; ++key)
  {
    keyIsPressed[key] = false;
  }
}

void
KeyBuffer::setKeyUp (int key)
{
  if (key >= 0 && key <= GLFW_KEY_LAST)
  {
    keyIsPressed[key] = false;
  }
}

bool
KeyBuffer::isKeyDown (int key) const
{
  if (key >= 0 && key <= GLFW_KEY_LAST)
  {
    return keyIsPressed[key];
  }

  return false;
}