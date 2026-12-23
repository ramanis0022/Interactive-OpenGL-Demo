/// \file MyScene.hpp
/// \brief Declaration of MyScene class.
/// \author Sohil Ramani
/// \version A08

#ifndef MY_SCENE_HPP
#define MY_SCENE_HPP

#include "OpenGLContext.hpp"
#include "Scene.hpp"
#include "ShaderProgram.hpp"

class MyScene : public Scene
{
public:
  MyScene (OpenGLContext* context, ShaderProgram* colorsShader,
           ShaderProgram* normalsShader);

  MyScene (const MyScene&) = delete;

  MyScene&
  operator= (const MyScene&) = delete;
};

#endif