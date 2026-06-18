#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <stddef.h>
#include <cmath>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "shader.h"
#include "mesh.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

class Model 
{
  public:
    Model(char * path)
    {
        loadModel(path);
    }
    
    /// @brief Draws the model by drawing each mesh that makes up the model.
    /// @param shader The shader you want to draw the model with.
    void Draw(Shader &shader) {
      for (unsigned int i = 0; i < meshes.size(); i++) {
        meshes[i].Draw(shader);
      }
    }

  private:
    // model data
    std::vector<Mesh> meshes;
    std::string directory; // required to locate and load textures

    /// @brief Imports the model using Assimp and starts the processNode
    /// recursion at the root node.
    /// @param path The path of the model file in the filesystem.
    void loadModel(std::string path) {
      Assimp::Importer importer;
      const aiScene * scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);
      
      if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
      }
  
      directory = path.substr(0, path.find_last_of('/'));
      processNode(scene->mRootNode, scene);
    }

    /// @brief Recursively traverses the Assimp model tree in node-children
    /// order, processing all meshes in the node.
    /// @param node 
    /// @param scene 
    void processNode(aiNode * node, const aiScene * scene) {
      for (int i = 0; i < node->mNumMeshes; i++) {
        aiMesh * mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh, scene));
      }
      for (int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
      }
    }

    Mesh processMesh(aiMesh * mesh, const aiScene *scene) {
      std::vector<Vertex> vertices;
      std::vector<unsigned int> indices;
      std::vector<Texture> textures;
      
      // vertices
      for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;
        glm::vec3 vector;
        
        vector.x = mesh->mVertices[i].x;
        vector.y = mesh->mVertices[i].y;
        vector.z = mesh->mVertices[i].z;
        vertex.Position = vector;

        vector.x = mesh->mNormals[i].x;
        vector.y = mesh->mNormals[i].y;
        vector.z = mesh->mNormals[i].z;
        vertex.Normal = vector;

        if (mesh->mTextureCoords[0]) {
          glm::vec2 vec;
          vec.x = mesh->mTextureCoords[0][i].x;
          vec.y = mesh->mTextureCoords[0][i].y;
          vertex.TexCoords = vec;
        } else {
          vertex.TexCoords = glm::vec2(0.0f, 0.0f);
        }

        vertices.push_back(vertex);
      }

      // indices
      for (int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (int i = 0; i < face.mNumIndices; i++) {
          indices.push_back(face.mIndices[i]);
        }
      }

      // materials
      if (mesh->mMaterialIndex >= 0) {
        aiMaterial * material = scene->mMaterials[mesh->mMaterialIndex];
        std::vector<Texture> diffuseMaps = loadMaterialTextures(
          material, aiTextureType_DIFFUSE, "texture_diffuse"
        );
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
      }

      return Mesh(vertices, indices, textures);
    }
    std::vector<Texture> loadMaterialTextures(aiMaterial * mat,
      aiTextureType type, std::string typeName) {
      
      std::vector<Texture> textures;
      int texCount = mat->GetTextureCount(type);
      for (int i = 0; i < texCount; i++) {
        aiString str;
        mat->GetTexture(type, i, &str);
        Texture texture;
        texture.id = TextureFromFile(str.C_Str(), directory);
        texture.type = typeName;
        texture.path = str.C_Str();
        textures.push_back(texture);
      }
      return textures;
    }

    unsigned int TextureFromFile(const char * file, std::string directory) {
      //stbi_set_flip_vertically_on_load(true);
      glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
      std::string texturePath = directory + "/" + file;
      std::cout << texturePath << "\n";

      unsigned int texture;
      glGenTextures(1, &texture);

      int width, height, nColorChannels;
      unsigned char * data = stbi_load(
        texturePath.c_str(), &width, &height, &nColorChannels, 0
      );
      if (!data) {
        std::cout << "Failed to load texture." << std::endl;
        stbi_image_free(data);
        return texture;
      }

      GLenum format;
      if (nColorChannels == 1) {
        format = GL_RED;
      }
      else if (nColorChannels == 3) {
        format = GL_RGB;
      }
      else if (nColorChannels == 4) {
        format = GL_RGBA;
      }

      glBindTexture(GL_TEXTURE_2D, texture);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);

      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

      stbi_image_free(data);
      return texture;
    }
    
};


#endif