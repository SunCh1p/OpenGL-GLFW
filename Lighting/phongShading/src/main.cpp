#include <iostream>
//third party
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/geometric.hpp>
//local libraries
#include <Cube.h>
#include <Shader.h>
#include <TextureManager.h>
#include <Camera.h>

//constants
const int WIN_W{800};
const int WIN_H{600};

//camera vars
float lastX{400}, lastY{300};
float yaw{-90.0f}, pitch{0.0f};
bool firstMouse{true};
float fov{45.0f};
glm::vec3 cameraPos{glm::vec3(0.0f,0.0f,3.0f)};
glm::vec3 cameraFront{glm::vec3(0.0f, 0.0f, -1.0f)};
glm::vec3 cameraUp{glm::vec3(0.0f, 1.0f, 0.0f)};

//deltaTime vars
float deltaTime{0.0f}, lastFrame{0.0f};

//function prototypes
void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow*, double xoffset, double yoffset);

//custom objects used by program
Shader cubeShader;
TextureManager texManager;
Camera cam(cameraPos, cameraUp, yaw, pitch);

int main(){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window{glfwCreateWindow(WIN_W, WIN_H, "PhongShadingDemo", nullptr, nullptr)};
    if(!window){
        glfwTerminate();
        std::cerr << "Failed to create GLFW window" << std::endl;
        return -1;
    }
    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        glfwTerminate();
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glViewport(0,0,WIN_W, WIN_H);
    glEnable(GL_DEPTH_TEST);

    //register callbacks
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    //load textures
    texManager.loadTexture("kelp", "assets/images/kelp.jpg");
    texManager.loadTexture("glowstone", "assets/images/glowstone.png");
    //load shaders
    cubeShader.registerShaderSource(ShaderTypes::VERTEX_SHADER, "assets/shaders/vCubeShader.glsl");
    cubeShader.registerShaderSource(ShaderTypes::FRAGMENT_SHADER, "assets/shaders/fCubeShader.glsl");
    cubeShader.compileShaders();
    //tell opengl for eachsampler to which texture unit it belongs to
    cubeShader.useShader();
    glUniform1i(glGetUniformLocation(cubeShader.getID(),"texture1"), 0);
    glUniform1i(glGetUniformLocation(cubeShader.getID(),"texture2"), 1);

    //capture cursor enabled
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //set cube positions
    glm::vec3 cubePositions[]{
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };
    //create cube object
    Cube cube;

    while(!glfwWindowShouldClose(window)){
        processInput(window);
        //clear screen and reset depth buffer
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int modelLoc = glGetUniformLocation(cubeShader.getID(), "model");
        int viewLoc = glGetUniformLocation(cubeShader.getID(), "view");
        int projectionLoc = glGetUniformLocation(cubeShader.getID(), "projection");

        glm::mat4 view;
        view = cam.GetViewMatrix();
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(cam.Zoom), 800.0f/600.0f, 0.1f, 100.0f);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texManager.getTexture("kelp"));
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texManager.getTexture("glowstone"));

        //set view and projection matrices in cubeShader
        cubeShader.useShader();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        //for each cube we want to draw, set model matrix and then draw the cube
        for(size_t i{0}; i < 10; i++){
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle{15.0f*i};
            if(angle == 0.0f){
                angle = 15.0f;
            }
            if(i%3==0){
                angle *= -1.0f;
            }
            model = glm::rotate(model, (float)glfwGetTime()*glm::radians(angle), glm::vec3(0.5f, 1.0f, 0.0f));
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
            cube.draw();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
        //calculate delta time
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
    }
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::FORWARD, deltaTime);
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::BACKWARD, deltaTime);
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::LEFT, deltaTime);
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::RIGHT, deltaTime);
    }
}

void mouse_callback(GLFWwindow* window, double x, double y){
    float xpos = static_cast<float>(x);
    float ypos = static_cast<float>(y);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    cam.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset){
    cam.ProcessMouseScroll(static_cast<float>(yoffset));
}
