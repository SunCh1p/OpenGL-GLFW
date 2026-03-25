#include "shader.h"

namespace blaha{
    Shader::Shader(){
        m_ID = glCreateProgram();
    }

    [[nodiscard]] bool Shader::registerShaderSource(ShaderTypes sType, std::string path){
        m_shaderTypeToPath[sType]=path;
        if(m_shaderTypeToPath[sType] != path){
            return false;
        }
        return true;
    }

    [[nodiscard]] bool Shader::compileShaders(){
        if(m_shaderTypeToPath.find(ShaderTypes::VERTEX_SHADER) == m_shaderTypeToPath.end()){
            std::cout << "ERROR::SHADER::NO_VERTEX_SHADER_REGISTERED" << std::endl;
            return false;
        }
        if(m_shaderTypeToPath.find(ShaderTypes::FRAGMENT_SHADER) == m_shaderTypeToPath.end()){
            std::cout << "ERROR::SHADER::NO_FRAGMENT_SHADER_REGISTERED" << std::endl;
            return false;
        }

        std::string vertexShaderSource, fragmentShaderSource;
        std::ifstream vertexShaderSourceFile, fragmentShaderSourceFile;
        //ensure ifstream objects can throw exceptions
        vertexShaderSourceFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fragmentShaderSourceFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try{
            vertexShaderSourceFile.open(m_shaderTypeToPath[ShaderTypes::VERTEX_SHADER]);
            fragmentShaderSourceFile.open(m_shaderTypeToPath[ShaderTypes::FRAGMENT_SHADER]);
            std::stringstream vertexShaderStream, fragmentShaderStream;
            vertexShaderStream << vertexShaderSourceFile.rdbuf();
            fragmentShaderStream << fragmentShaderSourceFile.rdbuf();
            vertexShaderSourceFile.close();
            fragmentShaderSourceFile.close();
            vertexShaderSource = vertexShaderStream.str();
            fragmentShaderSource = fragmentShaderStream.str();
        } catch (const std::ifstream::failure& e){
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
            return false;
        }
        const char* vShaderCode = vertexShaderSource.c_str();
        const char* fShaderCode = fragmentShaderSource.c_str();

        unsigned int vertex, fragment;
        int success;
        char infoLog[512];
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        //print errors if any
        glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(vertex, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILESHADERS::COMPILATION_FAILED\n" << infoLog << std::endl;
            return false;
        };

        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(fragment, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILESHADERS::COMPILATION_FAILED\n" << infoLog << std::endl;
            return false;
        }
        
        glAttachShader(m_ID, vertex);
        glAttachShader(m_ID, fragment);
        glLinkProgram(m_ID);
        glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
        if(!success){
            glGetProgramInfoLog(m_ID, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
            return false;
        }
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return true;
    }

    void Shader::useShader(){
        glUseProgram(m_ID);
    }
}