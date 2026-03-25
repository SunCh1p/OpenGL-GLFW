
//include glad
#include <glad/glad.h>
//include glfw
#include <GLFW/glfw3.h>

#include <iostream>
#include <string>
#include <vector>
//function prototypes
void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
int main(int argc, char *argv[]){
    bool drawTriangle{true};
    std::string programName {"Look I drew a fucking triangle"};
    //process argc and argv
    if(argc > 1){
        if(argv[1] == std::string("Square")){
            drawTriangle = false;
            programName = "Look I drew a fucking square";
        }
    }

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //TODO add compiler definition so that if we are macos, this code is used
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(800, 600, programName.c_str(), NULL, NULL);
    if(window == nullptr){
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    //initialize glad
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //register callbacks
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //initialize viewport
    glViewport(0, 0, 800, 600);
    std::vector<float> vertices;
    std::vector<int> indices;
    if(drawTriangle){
        /*set up triangle for drawing*/
        vertices = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f, 0.5f, 0.0f
        };
    } else {
        /*set up rectangle for drawing*/
        vertices = {
            0.5f,  0.5f, 0.0f,  // top right
            0.5f, -0.5f, 0.0f,  // bottom right
            -0.5f, -0.5f, 0.0f,  // bottom left
            -0.5f,  0.5f, 0.0f 
        };
        indices = {
            0, 1, 3, 
            1, 2, 3
        };
    }
    /*Set up triangle for drawing*/
    //define vertices for triangle in NDC

    /*Set up Vertex shader*/
    //create shader
    const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
    //create vertex shader 
    unsigned int vertexShader{glCreateShader(GL_VERTEX_SHADER)};
    //compile shader source code
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    //check if shader successfully compiled
    {
        int  success;
        char infoLog[512];
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }

    /*Set up fragment shader*/
    //set up shader source code
    const char *fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);"
        "}\0";
    //create fragment shader
    unsigned int fragmentShader{glCreateShader(GL_FRAGMENT_SHADER)};
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    //check if shader successfully compiled
    {
        int  success;
        char infoLog[512];
        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }

    //Create shader program
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    //check if linking shader program failed
    {
        int  success;
        char infoLog[512];
        glGetShaderiv(shaderProgram, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(shaderProgram, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }
    //activate program object
    glUseProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    //initialize vao and bind vbos and attributes and unbind vao for later use
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    //bind vertex array object
    glBindVertexArray(VAO);
    //create VBO
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    //bind created buffer to target buffer type(GL_ARRAY_BUFFER)
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    //load vertice data into VBO(which is in gpu memory managed by VBO)
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(vertices[0]), vertices.data(), GL_STATIC_DRAW);

    unsigned int EBO;
    if(!drawTriangle){
        std::cout << "Here" << std::endl;
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size()* sizeof(indices[0]), indices.data(), GL_STATIC_DRAW);
    }
    //set our vertex atttribute pointers
    glVertexAttribPointer(0,3,GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //optional unbind vao for later use but since we are only using the one, no need

    //render loop in glfw
    while(!glfwWindowShouldClose(window)){
        //input
        processInput(window);
        //logic
        //rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        //draw triangle
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        if(drawTriangle){
            glDrawArrays(GL_TRIANGLES,0, 3);
        } else {
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        glBindVertexArray(0);


        //check and call events and swap the buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
//function for handling input
void processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
}

//callback function definitions
void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0,0,width,height);
}