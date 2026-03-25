#ifndef SHADER_H
#define SHADER_H
#include <glad/glad.h>
#include <string>
#include <unordered_map>
#include <iostream>
#include <sstream>
#include <fstream>
namespace blaha{
    enum class ShaderTypes{
        VERTEX_SHADER,
        GEOMETRY_SHADER,
        FRAGMENT_SHADER
    };
    class Shader{
        public:
            Shader();
            [[nodiscard]]bool registerShaderSource(ShaderTypes sType, std::string path);
            // [[nodiscard]]bool deregisterShaderSource();
            [[nodiscard]]bool compileShaders();
            void useShader();
            unsigned int getId(){return m_ID;}
        private:
            //stores paths to shader sources so that they can be reused or modified
            std::unordered_map<ShaderTypes, std::string> m_shaderTypeToPath;
            //ID to shader program
            unsigned int m_ID;
    };
}

#endif