/// \file Scene.cpp
/// \brief Implementation of Scene class and any associated global functions.
/// \author Sohil Ramani
/// \version A06

#include "Scene.hpp"

Scene::Scene ()
  : m_ambientIntensity (0.2f, 0.2f, 0.2f)
  , m_lightingShader (nullptr)
{
  m_activeMesh = m_meshes.end ();
}

Scene::~Scene ()
{
  clear ();
}

void
Scene::add (const std::string& meshName, std::unique_ptr<Mesh> mesh)
{
  bool wasEmpty = m_meshes.empty ();
  auto result = m_meshes.insert (std::make_pair (meshName, std::move (mesh)));
  if (wasEmpty)
  {
    m_activeMesh = result.first;
  }
}

void
Scene::remove (const std::string& meshName)
{
  auto it = m_meshes.find (meshName);
  if (it != m_meshes.end ())
  {
    if (it == m_activeMesh)
    {
      if (m_meshes.size () == 1)
      {
        m_activeMesh = m_meshes.end ();
      }
      else
      {
        // Advance iterator to the next mesh (wrapping around if necessary) before erasing
        m_activeMesh++;
        if (m_activeMesh == m_meshes.end ())
        {
          m_activeMesh = m_meshes.begin ();
        }
      }
    }
    m_meshes.erase (it);
  }
}

void
Scene::clear ()
{
  m_meshes.clear ();
  m_activeMesh = m_meshes.end ();
}

void
Scene::addLight (std::unique_ptr<LightSource> light)
{
  if (m_lights.size () < MAX_LIGHTS)
  {
    m_lights.push_back (std::move (light));
  }
}

unsigned int
Scene::getNumLights () const
{
  return m_lights.size ();
}

LightSource*
Scene::getLight (unsigned int index)
{
  return m_lights.at (index).get ();
}

void
Scene::setAmbientIntensity (const Vector3& intensity)
{
  m_ambientIntensity = intensity;
}

void
Scene::setLightingShader (ShaderProgram* shader)
{
  m_lightingShader = shader;
}

void
Scene::draw (const Transform& viewMatrix, const Matrix4& projectionMatrix)
{
  if (m_lightingShader != nullptr)
  {
    m_lightingShader->enable ();
    m_lightingShader->setUniformVector3 ("uAmbientIntensity", m_ambientIntensity);
    m_lightingShader->setUniformInt ("uNumLights", m_lights.size ());
    for (unsigned int i = 0; i < m_lights.size (); ++i)
    {
      m_lights[i]->setUniforms (m_lightingShader, i, viewMatrix);
    }
    m_lightingShader->disable ();
  }

  for (auto& mesh : m_meshes)
  {
    mesh.second->draw (viewMatrix, projectionMatrix);
  }
}

bool
Scene::hasMesh (const std::string& meshName)
{
  return m_meshes.find (meshName) != m_meshes.end ();
}

Mesh*
Scene::getMesh (const std::string& meshName)
{
  return m_meshes.at (meshName).get ();
}

void
Scene::setActiveMesh (const std::string& meshName)
{
  m_activeMesh = m_meshes.find (meshName);
}

Mesh*
Scene::getActiveMesh ()
{
  if (m_activeMesh == m_meshes.end ())
  {
    return nullptr;
  }
  return m_activeMesh->second.get ();
}

void
Scene::activateNextMesh ()
{
  if (m_meshes.empty ())
  {
    return;
  }
  m_activeMesh++;
  if (m_activeMesh == m_meshes.end ())
  {
    m_activeMesh = m_meshes.begin ();
  }
}

void
Scene::activatePreviousMesh ()
{
  if (m_meshes.empty ())
  {
    return;
  }
  if (m_activeMesh == m_meshes.begin ())
  {
    m_activeMesh = m_meshes.end ();
  }
  m_activeMesh--;
}