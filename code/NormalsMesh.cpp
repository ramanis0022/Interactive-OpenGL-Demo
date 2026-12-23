/// \file NormalsMesh.cpp
/// \brief Implementation of NormalsMesh class.
/// \author Sohil Ramani
/// \version A08

#include "NormalsMesh.hpp"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <iostream>

NormalsMesh::NormalsMesh (OpenGLContext* context, ShaderProgram* shaderProgram)
  : Mesh (context, shaderProgram)
{
}

NormalsMesh::NormalsMesh (OpenGLContext* context, ShaderProgram* shader,
                          std::string filename, unsigned int meshNum)
  : NormalsMesh (context, shader)
{
  Assimp::Importer importer;
  unsigned int flags =
    aiProcess_Triangulate              // convert all shapes to triangles
    | aiProcess_GenSmoothNormals       // create vertex normals if not there
    | aiProcess_JoinIdenticalVertices; // combine vertices for indexing
  const aiScene* scene = importer.ReadFile (filename, flags);
  if (scene == nullptr)
  {
    auto error = importer.GetErrorString ();
    std::cerr << "Failed to load model " << filename << " with error " << error
              << std::endl;
  }
  else
  {
    if (meshNum >= scene->mNumMeshes)
    {
      std::cerr << "Could not read mesh " << meshNum << " from " << filename
                << " because it only has " << scene->mNumMeshes << " meshes."
                << std::endl;
    }
    else
    {
      const aiMesh* mesh = scene->mMeshes[meshNum];
      if (mesh->mMaterialIndex < scene->mNumMaterials)
        setMaterial (Material (scene->mMaterials[mesh->mMaterialIndex]));
      std::vector<float> vertexData;
      std::vector<unsigned int> indexes;
      for (unsigned vertexNum = 0; vertexNum < mesh->mNumVertices; ++vertexNum)
      {
        vertexData.push_back (mesh->mVertices[vertexNum].x);
        vertexData.push_back (mesh->mVertices[vertexNum].y);
        vertexData.push_back (mesh->mVertices[vertexNum].z);
        vertexData.push_back (mesh->mNormals[vertexNum].x);
        vertexData.push_back (mesh->mNormals[vertexNum].y);
        vertexData.push_back (mesh->mNormals[vertexNum].z);
      }
      for (unsigned int faceNum = 0; faceNum < mesh->mNumFaces; ++faceNum)
      {
        const aiFace& face = mesh->mFaces[faceNum];
        for (unsigned int indexNum = 0; indexNum < 3; ++indexNum)
        {
          unsigned int vertexNum = face.mIndices[indexNum];
          indexes.push_back (vertexNum);
        }
      }
      addGeometry (vertexData);
      addIndices (indexes);
    }
  }
}

NormalsMesh::~NormalsMesh ()
{
}

void
NormalsMesh::setMaterial (const Material& material)
{
  m_material = material;
}

void
NormalsMesh::setUniforms (ShaderProgram* shader)
{
  m_material.setUniforms (shader);
  shader->setUniformInt ("uHasTexture", 0);
}

unsigned int
NormalsMesh::getFloatsPerVertex () const
{
  return 6;
}

void
NormalsMesh::enableAttributes ()
{
  Mesh::enableAttributes ();
  m_context->vertexAttribPointer (2, 3, GL_FLOAT, GL_FALSE,
                                  getFloatsPerVertex () * sizeof (float),
                                  (GLvoid*)(3 * sizeof (float)));
  m_context->enableVertexAttribArray (2);
}