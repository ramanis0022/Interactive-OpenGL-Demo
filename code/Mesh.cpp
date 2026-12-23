/// \file Mesh.cpp
/// \brief Implementation of Mesh class and any associated global functions.
/// \author Sohil Ramani
/// \version A08

#include "Mesh.hpp"
#include <cassert>

Mesh::Mesh (OpenGLContext* context, ShaderProgram* shaderProgram)
  : m_context (context)
  , m_world ()
  , m_shaderProgram (shaderProgram)
  , m_vao (0)
  , m_vbo (0)
  , m_numVertices (0)
  , m_ibo (0)
{
  m_context->genVertexArrays (1, &m_vao);
  m_context->genBuffers (1, &m_vbo);
  m_context->genBuffers (1, &m_ibo);
}

Mesh::~Mesh ()
{
  m_context->deleteVertexArrays (1, &m_vao);
  m_context->deleteBuffers (1, &m_vbo);
  m_context->deleteBuffers (1, &m_ibo);
}

void
Mesh::addGeometry (const std::vector<float>& geometry)
{
  assert (geometry.size () % getFloatsPerVertex () == 0);
  m_geometry.insert (m_geometry.end (), geometry.begin (), geometry.end ());
}

/// \brief Adds additional triangles to this Mesh.
/// \param[in] indices A collection of indices into the vertex buffer for 1
///   or more triangles.  There must be 3 indices per triangle.
/// \pre This Mesh has not yet been prepared.
/// \post The indices have been appended to this Mesh's internal index store
///   for future use.
void
Mesh::addIndices (const std::vector<unsigned int>& indices)
{
  m_indices.insert (m_indices.end (), indices.begin (), indices.end ());
}

void
Mesh::prepareVao ()
{
  m_context->bindVertexArray (m_vao);

  m_context->bindBuffer (GL_ARRAY_BUFFER, m_vbo);
  m_context->bufferData (GL_ARRAY_BUFFER, m_geometry.size () * sizeof (float),
                         m_geometry.data (), GL_STATIC_DRAW);

  m_context->bindBuffer (GL_ELEMENT_ARRAY_BUFFER, m_ibo);
  m_context->bufferData (GL_ELEMENT_ARRAY_BUFFER,
                         m_indices.size () * sizeof (unsigned int),
                         m_indices.data (), GL_STATIC_DRAW);

  enableAttributes ();

  m_numVertices = m_geometry.size () / getFloatsPerVertex ();
  m_context->bindVertexArray (0);

}

void
Mesh::draw (const Transform& viewMatrix,
            const Matrix4& projectionMatrix)
{
  m_shaderProgram->enable ();

  // Combine view matrix and mesh world matrix: ModelView = View * World
  Transform modelViewTransform = viewMatrix;
  modelViewTransform.combine (m_world);

  m_shaderProgram->setUniformMatrix ("uModelView",
                                   modelViewTransform.getTransform ());
  m_shaderProgram->setUniformMatrix ("uProjection", projectionMatrix);
  setUniforms (m_shaderProgram);

  m_context->bindVertexArray (m_vao);

  m_context->drawElements (
    GL_TRIANGLES, static_cast<GLsizei> (m_indices.size ()), GL_UNSIGNED_INT, 0);

  m_context->bindVertexArray (0);

  m_shaderProgram->disable ();
}

Transform
Mesh::getWorld () const
{
  return m_world;
}

/// \brief Gets the number of floats used to represent each vertex.
/// \return The number of floats used for each vertex.
unsigned int
Mesh::getFloatsPerVertex () const
{
  return 3;
}

/// \brief Enables VAO attributes.
/// \pre This Mesh's VAO has been bound.
/// \post Any attributes (positions, colors, normals, texture coordinates)
///   have been enabled and configured.
/// This should only be called from the middle of prepareVao().
void
Mesh::setUniforms (ShaderProgram*)
{
}

void
Mesh::enableAttributes ()
{
  m_context->vertexAttribPointer (0, 3, GL_FLOAT, GL_FALSE, getFloatsPerVertex () * sizeof (float),
                                  (GLvoid*)0);
  m_context->enableVertexAttribArray (0);
}

void
Mesh::moveRight (float distance)
{
  m_world.moveRight (distance);
}

void
Mesh::moveUp (float distance)
{
  m_world.moveUp (distance);
}

void
Mesh::moveBack (float distance)
{
  m_world.moveBack (distance);
}

void
Mesh::moveWorld (float distance, const Vector3& worldDirection)
{
  m_world.moveWorld (distance, worldDirection);
}

void
Mesh::pitch (float angleDegrees)
{
  m_world.pitch (angleDegrees);
}

void
Mesh::yaw (float angleDegrees)
{
  m_world.yaw (angleDegrees);
}

void
Mesh::roll (float angleDegrees)
{
  m_world.roll (angleDegrees);
}

void
Mesh::rotateLocal (float angleDegrees, const Vector3& axis)
{
  m_world.rotateLocal (angleDegrees, axis);
}

void
Mesh::rotateWorld (float angleDegrees, const Vector3& axis)
{
  m_world.rotateWorld (angleDegrees, axis);
}

void
Mesh::alignWithWorldY ()
{
  m_world.alignWithWorldY ();
}

void
Mesh::scaleLocal (float scale)
{
  m_world.scaleLocal (scale);
}

void
Mesh::scaleLocal (float scaleX, float scaleY, float scaleZ)
{
  m_world.scaleLocal (scaleX, scaleY, scaleZ);
}
