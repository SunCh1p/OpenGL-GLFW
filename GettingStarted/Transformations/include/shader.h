#ifndef SHADER_H
#define SHADER_H
#include <string>
#include <glad/glad.h>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <iostream>


enum class ShaderTypes{
    VERTEX_SHADER,
    GEOMETRY_SHADER,
    FRAGMENT_SHADER
};

class Shader{
    public:
        Shader();
        void registerShaderSource(ShaderTypes sType, std::string path);
        void compileShaders();
        void useShader();
        unsigned int getID(){return m_ID;}
    private:
        std::unordered_map<ShaderTypes, std::string> m_shaderTypeToPath;
        unsigned int m_ID;
        bool m_programCreated{false};
};
#endif