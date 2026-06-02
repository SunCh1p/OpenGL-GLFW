/***
 * file: src/main.cpp
 * author: Connor Blaha
 * last edited: 5/21/2026
 * 
***/
//standard template library
#include <iostream>
#include <cmath>
//third party
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/geometric.hpp>
//local libraries
#include <Colors.h>
#include <Cube.h>
#include <Shader.h>
#include <TextureManager.h>
#include <Camera.h>
#include <Axis.h>

//constants
const int WIN_W{800};
const int WIN_H{600};
const double PI{3.141592653589793238463};
const int DPS{20}; //degrees per second

//camera vars
float lastX{400}, lastY{300};
float yaw{-90.0f}, pitch{0.0f};
bool firstMouse{true};
float fov{45.0f};
glm::vec3 cameraPos{glm::vec3(0.0f,0.0f,3.0f)};
glm::vec3 cameraFront{glm::vec3(0.0f, 0.0f, -1.0f)};
glm::vec3 cameraUp{glm::vec3(0.0f, 1.0f, 0.0f)};

//light vars
glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
glm::vec3 lightColor{Colors::WHITE};
glm::vec3 lightAmbient(0.2f, 0.2, 0.2f);
glm::vec3 lightDiffuse(0.5f, 0.5f, 0.5f);
glm::vec3 lightSpecular(1.0f, 1.0f, 1.0f);

//textured cube var
glm::vec3 texturedCubePos(3.0f, 0.5f, -3.0f);
//deltaTime vars
float deltaTime{0.0f}, lastFrame{0.0f};

//function prototypes
void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow*, double xoffset, double yoffset);

//custom objects used by program
Shader lightShader; //shader for light object
Shader lightCubeShader; //shader for light cube
Shader lightAxisShader; //shader for axis
Shader texturedCubeShader; //shader for textured cube
Camera cam(cameraPos, cameraUp, yaw, pitch);
TextureManager textureManager{};

//colors used by cube and light
glm::vec3 coral(1.0f, 0.5f, 0.31f);
glm::vec3 white(1.0f, 1.0f, 1.0f);

//ambient strength used in shaders
float ambientStrength{0.1f};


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

    //load axis shader
    lightAxisShader.registerShaderSource(ShaderTypes::VERTEX_SHADER, "assets/shaders/axis/vAxisShader.glsl");
    lightAxisShader.registerShaderSource(ShaderTypes::FRAGMENT_SHADER, "assets/shaders/axis/fAxisShader.glsl");
    lightAxisShader.compileShaders();

    //load light shader
    lightShader.registerShaderSource(ShaderTypes::VERTEX_SHADER, "assets/shaders/lighting/vlight.glsl");
    lightShader.registerShaderSource(ShaderTypes::FRAGMENT_SHADER, "assets/shaders/lighting/flight.glsl");
    lightShader.compileShaders();

    //load light cube shader
    lightCubeShader.registerShaderSource(ShaderTypes::VERTEX_SHADER, "assets/shaders/lighting/vlightCube.glsl");
    lightCubeShader.registerShaderSource(ShaderTypes::FRAGMENT_SHADER, "assets/shaders/lighting/flightCube.glsl");
    lightCubeShader.compileShaders();

    //load textured cube shader
    texturedCubeShader.registerShaderSource(ShaderTypes::VERTEX_SHADER, "assets/shaders/texturedCube/vtexturedCube.glsl");
    texturedCubeShader.registerShaderSource(ShaderTypes::FRAGMENT_SHADER, "assets/shaders/texturedCube/ftexturedCube.glsl");
    texturedCubeShader.compileShaders();

    //register callbacks
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    //capture cursor enabled
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //create cube object
    Cube cube;

    //create textured cube object
    TexCube texCube{};

    //create axis object
    Axis axis(100.0f);

    //load container.jpg texture
    textureManager.loadTexture("container_diffuse", "/assets/images/container_diffuse.png");
    textureManager.loadTexture("container_specular", "/assets/images/container_specular.png");

    //tell textured cube shader what texture unit our sampler texture belongs to
    texturedCubeShader.useShader();
    texturedCubeShader.setInt("material.diffuse", 0);
    texturedCubeShader.setInt("material.specular", 1);

    while(!glfwWindowShouldClose(window)){
        processInput(window);
	//logic to handle light position orbit around the cube
	//get new light position
	glm::vec3 newLightPos{lightPos};
	//r = sqrt(x^2 + y^2)
	double radius = sqrt(pow(lightPos.x,2)+pow(lightPos.z,2));
	//theta = atan2(y,x)
	double rads = std::atan2(lightPos.z, lightPos.x);
	//convert theta to degrees
	double theta = rads*180.0/PI;
	//increment theta by a set amount
	theta += (DPS*deltaTime);
	if(theta > 360.0) std::fmod(theta, 360.0);
	//convert theta back to rads
	rads = theta*PI/180.0;
	//set new x and z
	float newX = radius*cos(rads);
	float newZ = radius*sin(rads);
	//set x and z of lightpos while keeping y the same
	lightPos.x = newX;
	lightPos.z = newZ;
	//now we need light position to move up and down using sin function
	lightPos.y = sin(rads*4);
        //view and projection transformations
        glm::mat4 view;
        view = cam.GetViewMatrix();
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(cam.Zoom), 800.0f/600.0f, 0.1f, 100.0f);
        //render
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//logic to handle light color changes
	//lightColor.x = sin(glfwGetTime()*2.0f);
	//lightColor.y = sin(glfwGetTime()*0.7f);
	//lightColor.z = sin(glfwGetTime()*1.3f);
	//lightDiffuse = lightColor * glm::vec3(0.5f);
	//lightAmbient = lightDiffuse * glm::vec3(0.2f);

	//draw the axis
	lightAxisShader.useShader();
        glm::mat4 model = glm::mat4(1.0f);
	lightAxisShader.setMat4("model", model);
	lightAxisShader.setMat4("view", view);
	lightAxisShader.setMat4("projection", projection);
	axis.draw();

        //logic to draw light source
        lightShader.useShader();
	lightShader.setVec3("lightColor", lightColor.x, lightColor.y, lightColor.z);
	lightShader.setMat4("view", view);
	lightShader.setMat4("projection", projection);
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f));
	lightShader.setMat4("model", model);
        cube.draw();
        
        //logic to draw cube
        //lightCubeShader.useShader();
	//lightCubeShader.setVec3("lightPos", lightPos.x, lightPos.y, lightPos.z);
	//lightCubeShader.setMat4("view", view);
	//lightCubeShader.setMat4("projection", projection);
        model = glm::mat4(1.0f);
	//lightCubeShader.setMat4("model", model);
    	//lightCubeShader.setVec3("material.ambient", 1.0f, 0.5f, 0.31f);
    	//lightCubeShader.setVec3("material.diffuse", 1.0f, 0.5f, 0.31f);
    	//lightCubeShader.setVec3("material.specular", 0.5f, 0.5f, 0.5f);
    	//lightCubeShader.setFloat("material.shininess", 32.0f);
	//lightCubeShader.setVec3("light.ambient", lightAmbient.x, lightAmbient.y, lightAmbient.z);
	//lightCubeShader.setVec3("light.diffuse", lightDiffuse.x, lightDiffuse.y, lightDiffuse.z);
	//lightCubeShader.setVec3("light.specular", lightSpecular.x, lightSpecular.y, lightSpecular.z);
        //cube.draw();
	
	//logic to draw textured cube
	texturedCubeShader.useShader();
	//vertex shader uniforms
	texturedCubeShader.setVec3("lightPos", lightPos.x, lightPos.y, lightPos.z);
	texturedCubeShader.setMat4("view", view);
	texturedCubeShader.setMat4("projection", projection);
	//model = glm::translate(model, texturedCubePos);
       	texturedCubeShader.setMat4("model", model);
	//fragment shaders vars
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureManager.getTexture("container_diffuse"));
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, textureManager.getTexture("container_specular"));
	std::cout << "Diffuse ID: " << textureManager.getTexture("container_diffuse") << std::endl;
	std::cout << "Specular ID: " << textureManager.getTexture("container_specular") << std::endl;
	texturedCubeShader.setFloat("material.shininess", 64.0f);
	texturedCubeShader.setVec3("light.ambient", lightAmbient.x, lightAmbient.y, lightAmbient.z);
	texturedCubeShader.setVec3("light.diffuse", lightDiffuse.x, lightDiffuse.y, lightDiffuse.z);
	texturedCubeShader.setVec3("light.specular", lightSpecular.x, lightSpecular.y, lightSpecular.z);
	texCube.draw();	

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
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::UP, deltaTime);
    }
    if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
        cam.ProcessKeyboard(Camera_Movement::DOWN, deltaTime);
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
