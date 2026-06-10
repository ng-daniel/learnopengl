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
    std::string directory;

    void loadModel(std::string path) {
      Assimp::Importer importer;
      const aiScene * scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);
      
      if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
      }
      
      directory = path.substr(0, path.find_last_of('/'));
      processNode(scene->mRootNode, scene);
    }

    void processNode(aiNode * node, const aiScene *scene) {
      
    }

    Mesh processMesh(aiMesh * mesh, const aiScene *scene) {

    }
    std::vector<Texture> loadMaterialTextures(aiMaterial * mat, aiTextureType type, 
                                          std::string typeName);
};


#endif