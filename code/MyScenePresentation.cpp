/// \file MyScenePresentation.cpp
/// \brief Presentation scene demonstrating a grid-based area light.

#include "MyScenePresentation.hpp"

#include "ColorsMesh.hpp"
#include "Geometry.hpp"
#include "LightSource.hpp"
#include "Material.hpp"
#include "NormalsMesh.hpp"
#include "Primitives.hpp"
#include "TexturedMesh.hpp"

#include <memory>

MyScenePresentation::MyScenePresentation (OpenGLContext* context,
                                          ShaderProgram* colorsShader,
                                          ShaderProgram* normalsShader)
{
  setLightingShader (normalsShader);

  std::unique_ptr<TexturedMesh> Willow1 = std::make_unique<TexturedMesh> (
    context, normalsShader, "models/Willow1/Willow1.obj", 0);
  Willow1->scaleLocal (8.0f);
  Willow1->yaw (-90.0f);
  Willow1->moveRight (0.0f);
  Willow1->moveUp (-0.5f);
  Willow1->moveBack (0.5f);

  Willow1->prepareVao ();
  add ("Willow1", std::move (Willow1));

  std::unique_ptr<TexturedMesh> Willow2 = std::make_unique<TexturedMesh> (
    context, normalsShader, "models/Willow2/Willow2.obj", 0);
  Willow2->scaleLocal (6.5f);
  Willow2->yaw (-90.0f);
  Willow2->moveBack (0.0f);
  Willow2->moveRight (0.15f);
  Willow2->moveUp (-0.55f);
  Willow2->prepareVao ();
  add ("Willow2", std::move (Willow2));

  std::unique_ptr<TexturedMesh> Willow3 = std::make_unique<TexturedMesh> (
    context, normalsShader, "models/Willow3/Willow3.obj", 0);
  Willow3->scaleLocal (5.5f);
  Willow3->yaw (-135.0f);
  Willow3->moveBack (-1.75f);
  Willow3->moveRight (-0.75f);
  Willow3->moveUp (-0.6f);
  Willow3->prepareVao ();
  add ("Willow3", std::move (Willow3));

  setAmbientIntensity (Vector3 (0.0f, 0.0f, 0.0f));

  const Vector3 gridColor (0.5f, 0.5f, 0.5f);
  const Vector3 attenuation (1.0f, 0.02f, 0.003f);

  for (int row = -1; row <= 1; ++row)
  {
    for (int column = -1; column <= 1; ++column)
    {
      if (getNumLights () < MAX_LIGHTS)
      {
        addLight (std::make_unique<PointLightSource> (
          gridColor,
          Vector3 (static_cast<float> (column) * 2.5f,
                   15.0f + static_cast<float> (row) * 2.0f, 8.0f),
          attenuation));
      }
    }
  }
}
