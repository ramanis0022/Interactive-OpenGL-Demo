/// \file TexturedMesh.hpp
/// \brief Implementation of the TexturedMesh
/// \author Sohil Ramani
/// \version A10


#include "TexturedMesh.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <filesystem>
#include <iostream>

TexturedMesh::TexturedMesh (OpenGLContext* context, ShaderProgram* shader)
  : NormalsMesh (context, shader)
{
}

TexturedMesh::TexturedMesh (OpenGLContext* context, ShaderProgram* shader,
                            std::string fileName, unsigned int meshNum)
  : NormalsMesh (context, shader)
{
  Assimp::Importer importer;
  unsigned int flags = aiProcess_Triangulate
                       | aiProcess_GenSmoothNormals
                       | aiProcess_JoinIdenticalVertices;
  const aiScene* scene = importer.ReadFile (fileName, flags);
  if (scene == nullptr)
  {
    std::cerr << "Failed to load model " << fileName << " with error "
              << importer.GetErrorString () << std::endl;
    return;
  }
  if (meshNum >= scene->mNumMeshes)
  {
    std::cerr << "Could not read mesh " << meshNum << " from " << fileName
              << " because it only has " << scene->mNumMeshes << " meshes."
              << std::endl;
    return;
  }

  const aiMesh* mesh = scene->mMeshes[meshNum];
  if (mesh->mMaterialIndex < scene->mNumMaterials)
    setMaterial (Material (scene->mMaterials[mesh->mMaterialIndex]));

  std::vector<float> vertexData;
  std::vector<unsigned int> indexes;
  for (unsigned int vertexNum = 0; vertexNum < mesh->mNumVertices; ++vertexNum)
  {
    const aiVector3D& position = mesh->mVertices[vertexNum];
    const aiVector3D& normal = mesh->mNormals[vertexNum];
    vertexData.push_back (position.x);
    vertexData.push_back (position.y);
    vertexData.push_back (position.z);
    vertexData.push_back (normal.x);
    vertexData.push_back (normal.y);
    vertexData.push_back (normal.z);
    if (mesh->HasTextureCoords (0))
    {
      vertexData.push_back (mesh->mTextureCoords[0][vertexNum].x);
      vertexData.push_back (mesh->mTextureCoords[0][vertexNum].y);
    }
    else
    {
      vertexData.push_back (0.0f);
      vertexData.push_back (0.0f);
    }
  }
  for (unsigned int faceNum = 0; faceNum < mesh->mNumFaces; ++faceNum)
  {
    const aiFace& face = mesh->mFaces[faceNum];
    for (unsigned int indexNum = 0; indexNum < 3; ++indexNum)
      indexes.push_back (face.mIndices[indexNum]);
  }
  addGeometry (vertexData);
  addIndices (indexes);

  if (mesh->mMaterialIndex < scene->mNumMaterials)
  {
    const aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
    aiString texturePath;
    if (material->Get (AI_MATKEY_TEXTURE (aiTextureType_DIFFUSE, 0), texturePath)
        == AI_SUCCESS)
    {
      std::filesystem::path modelPath (fileName);
      std::filesystem::path textureFile (texturePath.C_Str ());
      if (textureFile.is_relative ())
        textureFile = modelPath.parent_path () / textureFile;
      m_texture = std::make_shared<Texture> (context, textureFile.string ());
    }
  }
}

TexturedMesh::~TexturedMesh ()
{
}

unsigned int
TexturedMesh::getFloatsPerVertex () const
{
  return 8;
}

void
TexturedMesh::setTexture (std::shared_ptr<Texture> texture)
{
  m_texture = texture;
}

std::shared_ptr<Texture>
TexturedMesh::getTexture () const
{
  return m_texture;
}

void
TexturedMesh::enableAttributes ()
{
  NormalsMesh::enableAttributes ();
  m_context->vertexAttribPointer (3, 2, GL_FLOAT, GL_FALSE,
                                  getFloatsPerVertex () * sizeof (float),
                                  (GLvoid*)(6 * sizeof (float)));
  m_context->enableVertexAttribArray (3);
}

void
TexturedMesh::setUniforms (ShaderProgram* shader)
{
  NormalsMesh::setUniforms (shader);
  if (m_texture)
  {
    m_context->activeTexture (GL_TEXTURE0);
    m_context->bindTexture (GL_TEXTURE_2D, m_texture->getId ());
    shader->setUniformInt ("uTexture", 0);
    shader->setUniformInt ("uHasTexture", 1);
  }
  else
  {
    shader->setUniformInt ("uHasTexture", 0);
  }

}
