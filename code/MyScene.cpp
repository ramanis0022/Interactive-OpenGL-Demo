/// \file MyScene.cpp
/// \brief Implementation of MyScene
/// \author Sohil Ramani
/// \version A08

#include "MyScene.hpp"
#include "Geometry.hpp"
#include "Primitives.hpp"
#include "ColorsMesh.hpp"
#include "NormalsMesh.hpp"
#include "TexturedMesh.hpp"
#include "LightSource.hpp"
#include "Material.hpp"

#include <memory>

MyScene::MyScene (OpenGLContext* context, ShaderProgram* colorsShader,
                  ShaderProgram* normalsShader)
{
  setLightingShader (normalsShader);

  std::unique_ptr<Mesh> cube1 = std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *cube1,
    makeCube (Vector3 (-2.0f, -2.0f, 0.0f), 2.0f, Vector3 (1.0f, 0.0f, 0.0f)),
    cube1->getFloatsPerVertex ());
  cube1->prepareVao ();
  add ("cube1", std::move (cube1));

  std::unique_ptr<Mesh> cube2 = std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *cube2,
    makeCube (Vector3 (2.0f, -2.0f, 0.0f), 2.0f, Vector3 (0.0f, 1.0f, 0.0f)),
    cube2->getFloatsPerVertex ());
  cube2->prepareVao ();
  add ("cube2", std::move (cube2));

  std::unique_ptr<Mesh> cube3 = std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *cube3,
    makeCube (Vector3 (-2.0f, 0.0f, 0.0f), 2.0f, Vector3 (0.0f, 0.0f, 1.0f)),
    cube3->getFloatsPerVertex ());
  cube3->prepareVao ();
  add ("cube3", std::move (cube3));

  std::unique_ptr<Mesh> cube4 = std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *cube4,
    makeCube (Vector3 (2.0f, 0.0f, 0.0f), 2.0f, Vector3 (1.0f, 1.0f, 0.0f)),
    cube4->getFloatsPerVertex ());
  cube4->prepareVao ();
  add ("cube4", std::move (cube4));

  std::vector<Triangle> cubeFaces = buildCube ();

  std::unique_ptr<Mesh> randomFaceCube =
    std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *randomFaceCube,
    dataWithFaceColors (cubeFaces,
                        generateRandomFaceColors (cubeFaces)),
    randomFaceCube->getFloatsPerVertex ());
  randomFaceCube->moveWorld (6.0f, Vector3 (1.0f, 0.0f, 0.0f));
  randomFaceCube->moveWorld (-2.0f, Vector3 (0.0f, 1.0f, 0.0f));
  randomFaceCube->prepareVao ();
  add ("randomFaceCube", std::move (randomFaceCube));

  std::unique_ptr<Mesh> randomVertexCube =
    std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *randomVertexCube,
    dataWithVertexColors (cubeFaces,
                          generateRandomVertexColors (cubeFaces)),
    randomVertexCube->getFloatsPerVertex ());
  randomVertexCube->moveWorld (6.0f, Vector3 (1.0f, 0.0f, 0.0f));
  randomVertexCube->moveWorld (2.0f, Vector3 (0.0f, 1.0f, 0.0f));
  randomVertexCube->prepareVao ();
  add ("randomVertexCube", std::move (randomVertexCube));

  std::vector<Vector3> faceNormals = computeFaceNormals (cubeFaces);
  std::unique_ptr<NormalsMesh> faceNormalCube =
    std::make_unique<NormalsMesh> (context, normalsShader);
  addIndexedGeometry (
    *faceNormalCube,
    dataWithFaceNormals (cubeFaces, faceNormals),
    faceNormalCube->getFloatsPerVertex ());
  faceNormalCube->moveWorld (10.0f, Vector3 (1.0f, 0.0f, 0.0f));
  faceNormalCube->moveWorld (-2.0f, Vector3 (0.0f, 1.0f, 0.0f));
  faceNormalCube->setMaterial (Material (
      Vector3 (0.15f, 0.15f, 0.35f),
      Vector3 (0.15f, 0.15f, 0.9f),
      Vector3 (0.7f, 0.7f, 1.0f),
      64.0f,
      Vector3 (0.0f, 0.0f, 0.0f)));
  faceNormalCube->prepareVao ();
  add ("faceNormalCube", std::move (faceNormalCube));

  std::vector<Vector3> vertexNormals =
    computeVertexNormals (cubeFaces, faceNormals);
  std::unique_ptr<NormalsMesh> vertexNormalCube =
    std::make_unique<NormalsMesh> (context, normalsShader);
  addIndexedGeometry (
    *vertexNormalCube,
    dataWithVertexNormals (cubeFaces, vertexNormals),
    vertexNormalCube->getFloatsPerVertex ());
  vertexNormalCube->moveWorld (10.0f, Vector3 (1.0f, 0.0f, 0.0f));
  vertexNormalCube->moveWorld (2.0f, Vector3 (0.0f, 1.0f, 0.0f));
  vertexNormalCube->setMaterial (Material (
      Vector3 (0.15f, 0.35f, 0.15f),
      Vector3 (0.15f, 0.9f, 0.15f),
      Vector3 (0.7f, 1.0f, 0.7f),
      64.0f,
      Vector3 (0.0f, 0.0f, 0.0f)));
  vertexNormalCube->prepareVao ();
  add ("vertexNormalCube", std::move (vertexNormalCube));

  std::unique_ptr<Mesh> pyramid =
    std::make_unique<ColorsMesh> (context, colorsShader);
  addIndexedGeometry (
    *pyramid,
    makePyramid (Vector3 (0.0f, 1.0f, 0.0f), 4.0f, Vector3 (1.0f, 0.0f, 1.0f)),
    pyramid->getFloatsPerVertex ());
  pyramid->prepareVao ();
  add ("pyramid", std::move (pyramid));

  std::unique_ptr<NormalsMesh> bear =
    std::make_unique<NormalsMesh> (context, normalsShader,
                                   "models/bear.obj", 0);
  bear->scaleLocal (0.1f);
  bear->moveWorld (0.0f, Vector3 (0.0f, 0.0f, 1.0f));
  bear->moveUp (-30.0f);
  bear->prepareVao ();
  add ("bear", std::move (bear));

  std::unique_ptr<TexturedMesh> lightCrate =
    std::make_unique<TexturedMesh> (
      context, normalsShader, "models/crate/crate.obj", 0);
  lightCrate->scaleLocal (1.25f);
  lightCrate->moveRight (-5.0f);
  lightCrate->moveUp (8.0f);
  lightCrate->prepareVao ();
  add ("lightCrate", std::move (lightCrate));

  std::unique_ptr<TexturedMesh> redCrate =
    std::make_unique<TexturedMesh> (
      context, normalsShader, "models/crate/crate.obj", 1);
  redCrate->scaleLocal (1.25f);
  redCrate->moveUp (8.0f);
  redCrate->prepareVao ();
  add ("redCrate", std::move (redCrate));

  std::unique_ptr<TexturedMesh> darkCrate =
    std::make_unique<TexturedMesh> (
      context, normalsShader, "models/crate/crate.obj", 2);
  darkCrate->scaleLocal (1.25f);
  darkCrate->moveRight (5.0f);
  darkCrate->moveUp (8.0f);
  darkCrate->prepareVao ();
  add ("darkCrate", std::move (darkCrate));

  setAmbientIntensity (Vector3 (0.15f, 0.15f, 0.15f));
  addLight (std::make_unique<DirectionalLightSource> (
      Vector3 (0.7f, 0.7f, 0.7f), Vector3 (0.2f, -1.0f, -0.5f)));
  addLight (std::make_unique<PointLightSource> (
      Vector3 (0.5f, 0.45f, 0.4f), Vector3 (8.0f, 4.0f, 8.0f),
      Vector3 (1.0f, 0.045f, 0.0075f)));
  addLight (std::make_unique<SpotLightSource> (
      Vector3 (0.7f, 0.7f, 0.7f), Vector3 (12.0f, 6.0f, 8.0f),
      Vector3 (1.0f, 0.022f, 0.0019f),
      Vector3 (-0.5f, -0.5f, -1.0f), 25.0f, 12.0f));
}