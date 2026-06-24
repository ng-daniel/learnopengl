#include <iostream>
#include <cmath>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "camera.h"
#include "model.h"

void framebuffer_size_callback(GLFWwindow * window, int width, int height);
void mouse_callback(GLFWwindow * window, double xpos, double ypos);
void scroll_callback(GLFWwindow * window, double xoffset, double yoffset);
void processInput(GLFWwindow * window);

const int SCR_WIDTH = 800;
const int SCR_HEIGHT = 800;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// keyboard mouse
float keyboardPanSensitivity = 0.25f;

// timing
float deltaTime = 0.0f;	
float lastFrame = 0.0f;

struct Material {
  glm::vec3 ambient;
  glm::vec3 diffuse;
  glm::vec3 specular;
  float shininess;
};
void setMaterialUniforms(Shader & shader, Material & material);

int main() {
  
  // initialize
  
  glfwInit();

  // GLFW 3.3 with core features only
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow * window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  glEnable(GL_DEPTH_TEST);

  // callbacks

  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetCursorPosCallback(window, mouse_callback);
  glfwSetScrollCallback(window, scroll_callback);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  Shader baseShader("src/basic.vert", "src/basic.frag");
  Shader lightMaterialShader("src/basic.vert", "src/basic_lighting_2.frag");

  Model myModel = Model("assets/pigeon/D0901B73.obj");
  Material myModelMaterial = {
    glm::vec3(0.2f, 0.2f, 0.2f),
    glm::vec3(0.5f, 0.5f, 0.5f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    32.0
  };

  Model ryujin = Model("assets/ryujin/ryujin5.obj");
  Material ryujinMaterial = {
    glm::vec3(0.2f, 0.2f, 0.2f),
    glm::vec3(0.5f, 0.5f, 0.5f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    5.0
  };

  Model cube = Model("assets/cube/cube.obj");
  Material cubeMaterial = {
    glm::vec3(0.2f, 0.2f, 0.2f),
    glm::vec3(0.5f, 0.5f, 0.5f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    32.0
  };
  struct PointLight {
    glm::vec3 position;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float constant;
    float linear;
    float quadratic;
  };

  struct DirectionalLight {
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
  } dirLight = {
    glm::vec3(-0.2f, -1.0f, -0.3f),
    glm::vec3(0.2f, 0.2f, 0.2f),
    glm::vec3(0.6f, 0.6f, 0.6f),
    glm::vec3(1.0f, 1.0f, 1.0f)
  };

  glm::vec3 position = glm::vec3(2.0f, 0.0f, 2.0f); // point light position
  float radius = glm::length(position);
  float lightSpeed = 5.0f; // speed of light movement
  PointLight pointLights = {
    position,
    glm::vec3(0.05f, 0.05f, 0.05f),
    glm::vec3(10.0f, 10.0f, 10.0f),
    glm::vec3(0.5f, 0.5f, 0.5f),
    1.0f,
    0.09f,
    0.032f
  };

  while (!glfwWindowShouldClose(window)) {
    
    // per-frame time logic
    // --------------------
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    // input
    // -----
    processInput(window);

    // rendering
    // ---------
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    lightMaterialShader.use();
    lightMaterialShader.setVec3("viewPos", camera.Position);

    lightMaterialShader.setVec3("dirLight.direction", dirLight.direction);
    lightMaterialShader.setVec3("dirLight.ambient", dirLight.ambient);
    lightMaterialShader.setVec3("dirLight.diffuse", dirLight.diffuse);
    lightMaterialShader.setVec3("dirLight.specular", dirLight.specular);
    
    glm::vec3 lightPos = glm::vec3(radius * cos(lightSpeed * glfwGetTime()), radius * 0.5f * sin(lightSpeed * 1.2f * glfwGetTime()) + 1.2f, radius * sin(lightSpeed * glfwGetTime()));
    pointLights.position = lightPos;


    // light params
    glm::vec3 lightColor = glm::vec3(1.0f);
    lightColor.x = sin(glfwGetTime() * 2.0f);
    lightColor.y = sin(glfwGetTime() * 0.7f);
    lightColor.z = sin(glfwGetTime() * 1.3f);
    lightColor = glm::abs(lightColor);
    pointLights.ambient = lightColor * glm::vec3(0.05f);
    pointLights.diffuse = lightColor * glm::vec3(0.8f);

    lightMaterialShader.setVec3("pointLights[0].position", pointLights.position);
    lightMaterialShader.setVec3("pointLights[0].ambient", pointLights.ambient);
    lightMaterialShader.setVec3("pointLights[0].diffuse", pointLights.diffuse);
    lightMaterialShader.setVec3("pointLights[0].specular", pointLights.specular);
    lightMaterialShader.setFloat("pointLights[0].constant", pointLights.constant);
    lightMaterialShader.setFloat("pointLights[0].linear", pointLights.linear);
    lightMaterialShader.setFloat("pointLights[0].quadratic", pointLights.quadratic);

    glm::mat4 view = camera.GetViewMatrix();    
    lightMaterialShader.setMat4("view", view);
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    lightMaterialShader.setMat4("projection", projection);
    glm::mat4 model;

      
    model = glm::mat4(1.0f);
    model = glm::translate(model, lightPos);
    model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));
    baseShader.use();
    baseShader.setMat4("view", view);
    baseShader.setMat4("projection", projection);
    baseShader.setMat4("model", model);
    setMaterialUniforms(baseShader, cubeMaterial);
    cube.Draw(baseShader);
    
    lightMaterialShader.use();

    model = glm::mat4(1.0f);
    model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));
    lightMaterialShader.setMat4("model", model);
    setMaterialUniforms(lightMaterialShader, myModelMaterial);
    myModel.Draw(lightMaterialShader);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(1.0f, 0.0f, 1.0f));
    lightMaterialShader.setMat4("model", model);
    setMaterialUniforms(lightMaterialShader, ryujinMaterial);
    ryujin.Draw(lightMaterialShader);

    // events and double buff
    // ------
    glfwPollEvents();
    glfwSwapBuffers(window);
  }

  glfwTerminate();
  return 0;
}

void framebuffer_size_callback(GLFWwindow * window, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow * window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }

  float cameraSpeed = 2.5f * deltaTime; // adjust accordingly
  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      camera.ProcessKeyboard(FORWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      camera.ProcessKeyboard(BACKWARD, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      camera.ProcessKeyboard(LEFT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      camera.ProcessKeyboard(RIGHT, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
      camera.ProcessKeyboard(UP, deltaTime);
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
      camera.ProcessKeyboard(DOWN, deltaTime);

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
      camera.ProcessMouseMovement(0, keyboardPanSensitivity);
  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
      camera.ProcessMouseMovement(0, -keyboardPanSensitivity);
  if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
      camera.ProcessMouseMovement(-keyboardPanSensitivity, 0);
  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
      camera.ProcessMouseMovement(keyboardPanSensitivity, 0);
}

/*
 * Given mouse Xpos and Ypos:
 * 1. compute offset from previous position and scale it by sensitivity
 * 2. accumulate the X offset in a yaw value, and the y offset in a pitch value
 * 3. compute an X, Y, and Z direction magnitude based on the yaw and pitch via trig
 * 4. normalize this vector to get the front camera direction
 */
void mouse_callback(GLFWwindow * window, double xpos, double ypos) {
  if (firstMouse)
  {
    lastX = xpos;
    lastY = ypos;
    firstMouse = false;
  }

  float xoffset = xpos - lastX;
  float yoffset = lastY - ypos; 
  lastX = xpos;
  lastY = ypos;

  float sensitivity = 0.1f;
  xoffset *= sensitivity;
  yoffset *= sensitivity;

  camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow * window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(yoffset);
}

void setMaterialUniforms(Shader & shader, Material & material) {
  shader.setVec3("material.ambient", material.ambient);
  shader.setVec3("material.diffuse", material.diffuse);
  shader.setVec3("material.specular", material.specular);
  shader.setFloat("material.shininess", material.shininess);
}