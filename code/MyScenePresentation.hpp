/// \file MyScenePresentation.hpp
/// \brief Declaration of the area-light presentation scene.

#ifndef MY_SCENE_PRESENTATION_HPP
#define MY_SCENE_PRESENTATION_HPP

#include "OpenGLContext.hpp"
#include "Scene.hpp"
#include "ShaderProgram.hpp"

class MyScenePresentation : public Scene
{
public:
  MyScenePresentation (OpenGLContext* context, ShaderProgram* colorsShader,
                       ShaderProgram* normalsShader);

  MyScenePresentation (const MyScenePresentation&) = delete;

  MyScenePresentation&
  operator= (const MyScenePresentation&) = delete;
};

#endif //MY_SCENE_PRESENTATION_HPP
