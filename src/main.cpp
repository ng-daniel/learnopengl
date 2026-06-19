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
  Model myModel = Model("assets/pigeon/D0901B73.obj");
  Model ryujin = Model("assets/ryujin/ryujin5.obj");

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
    
    baseShader.use();

    glm::mat4 view = camera.GetViewMatrix();    
    baseShader.setMat4("view", view);
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    baseShader.setMat4("projection", projection);
    glm::mat4 model = glm::mat4(1.0f);
    baseShader.setMat4("model", model);
    myModel.Draw(baseShader);

    model = glm::translate(model, glm::vec3(5.0f, 0.0f, 5.0f));
    model = glm::scale(model, glm::vec3(3.0f, 3.0f, 3.0f));
    baseShader.setMat4("model", model);
    ryujin.Draw(baseShader);
  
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
