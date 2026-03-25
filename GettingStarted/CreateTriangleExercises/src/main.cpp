#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>

//task 1, draw 2 triangles next to eachother using glDrawArrays by adding more vertices to your data *
//now create the 2 tiranlges using two different vaos and vbos for their data *
//create two shader programs where the second program uses a different fragment shader that outputs the color yellow; draw both triangles again where one outputs the color yellow*

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor=vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n";

const char *alternativeFragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor=vec4(1.0f, 1.0f, 0.0f, 1.0f);\n"
    "}\n";

int main(int argc, char** argv){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Exercises", NULL, NULL);
    if(window == nullptr){
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    //set up viewport which maps ndc to screen coords
    glViewport(0, 0, 800, 600);

    //set up vertices
    std::vector<float> vertices1{{
        0.0f, 0.0f, 0.0f, 
        -0.5f, 0.5f, 0.0f, 
        -0.5f, -0.5f, 0.0f}};

    std::vector<float> vertices2{{
        0.0f, 0.0f, 0.0f, 
        0.5f, -0.5f, 0.0f,
        0.5f, 0.5f, 0.0f}};

    //set up vertex and fragment shaders
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    {
        int success;
        char infoLog[512];
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }

    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    {
        int success;
        char infoLog[512];
        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }

    unsigned int alternativeFragmentShader;
    alternativeFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(alternativeFragmentShader, 1, &alternativeFragmentShaderSource, NULL);
    glCompileShader(alternativeFragmentShader);
    {
        int success;
        char infoLog[512];
        glGetShaderiv(alternativeFragmentShader, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(alternativeFragmentShader, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
    }

    //create and link shader program
    unsigned int shaderPrograms[2];
    shaderPrograms[0] = glCreateProgram();
    glAttachShader(shaderPrograms[0], vertexShader);
    glAttachShader(shaderPrograms[0], fragmentShader);
    glLinkProgram(shaderPrograms[0]);
    {
        int success;
        char infoLog[512];
        glGetShaderiv(shaderPrograms[0], GL_LINK_STATUS, &success);
        if(!success){
            glGetProgramInfoLog(shaderPrograms[0], 512, NULL, infoLog);
        }
    }
    
    shaderPrograms[1] = glCreateProgram();
    glAttachShader(shaderPrograms[1], vertexShader);
    glAttachShader(shaderPrograms[1], alternativeFragmentShader);
    glLinkProgram(shaderPrograms[1]);
    {
        int success;
        char infoLog[512];
        glGetShaderiv(shaderPrograms[1], GL_LINK_STATUS, &success);
        if(!success){
            glGetProgramInfoLog(shaderPrograms[1], 512, NULL, infoLog);
        }
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glDeleteShader(alternativeFragmentShader);

    //initialize vao and bind vbos and attributes and ubund vao for later user
    unsigned int VBOs[2], VAOs[2];
    glGenVertexArrays(2, VAOs);
    glGenBuffers(2, VBOs);

    glBindVertexArray(VAOs[0]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
    glBufferData(GL_ARRAY_BUFFER, vertices1.size()*sizeof(vertices1[0]), vertices1.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(VAOs[1]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
    glBufferData(GL_ARRAY_BUFFER, vertices2.size()*sizeof(vertices2[0]), vertices2.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //render loop
    while(!glfwWindowShouldClose(window)){


        //rendering
        glClearColor(0.2, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        //draw vertices
        glUseProgram(shaderPrograms[0]);
        glBindVertexArray(VAOs[0]);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glUseProgram(shaderPrograms[1]);
        glBindVertexArray(VAOs[1]);
        glDrawArrays(GL_TRIANGLES, 0, 3);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //deallocate all resources
    glDeleteVertexArrays(2, VAOs);
    glDeleteBuffers(2, VBOs);
    glDeleteProgram(shaderPrograms[0]);
    glDeleteProgram(shaderPrograms[1]);

    glfwTerminate();
    return 0;
}