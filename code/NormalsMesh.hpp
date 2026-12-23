/// \file NormalsMesh.hpp
/// \brief Declaration of NormalsMesh class.
/// \author Sohil Ramani
/// \version A08

#ifndef NORMALS_MESH_HPP
#define NORMALS_MESH_HPP

#include "Material.hpp"
#include "Mesh.hpp"
#include <string>

class NormalsMesh : public Mesh
{
public:
  NormalsMesh (OpenGLContext* context, ShaderProgram* shaderProgram);

  /// \brief Constructs a NormalsMesh with triangles pulled from a file.
  /// \param[in] context A pointer to an objec tthrough which the Mesh will be
  ///   able to make OpenGL calls.
  /// \param[in] shader A pointer to the shader program that should be used for
  ///   drawing this mesh.
  /// \param[in] fileName The name of the file this mesh's geometry should be
  ///   read from.
  /// \param[in] meshNum The 0-based index of which mesh from that file should
  ///   be used.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  /// \post If that file exists and contains a mesh of that number, the indexes
  ///   and geometry from it have been pre-populated into this Mesh.  Otherwise
  ///   this Mesh is empty and an error message has been printed.
  NormalsMesh (OpenGLContext* context, ShaderProgram* shader,
               std::string fileName, unsigned int meshNum);

  virtual ~NormalsMesh ();

  NormalsMesh (const NormalsMesh&) = delete;
  NormalsMesh&
  operator= (const NormalsMesh&) = delete;

  virtual unsigned int
  getFloatsPerVertex () const override;

  /// \brief Changes the Material this NormalsMesh is drawn with.
  /// \param[in] material The new Material.
  /// \post This NormalsMesh's Material is a copy of material.
  void
  setMaterial (const Material& material);

protected:
  virtual void
  enableAttributes () override;

  /// \brief Sets the uniforms that describe this NormalsMesh's Material.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post The Material's uniforms have been set.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader) override;

private:
  /// \brief How this NormalsMesh reflects (and emits) light.
  ///   Until setMaterial is called, this is a default Material.
  Material m_material;
};

#endif