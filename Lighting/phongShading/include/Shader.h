#ifndef SHADER_H
#define SHADER_H
#include <string>
#include <glad/glad.h>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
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
	void setFloat(const std::string& uniformName, const float& v);
	void setVec3(const std::string& uniformName, const float& v1, const float& v2, const float& v3);
	void setMat4(const std::string& uniformName, const glm::mat4& mat);
	void setInt(const std::string& uniformName, const int& val);
        unsigned int getID(){return m_ID;}
    private:
        std::unordered_map<ShaderTypes, std::string> m_shaderTypeToPath;
	std::unordered_map<std::string, int> m_stringToUniformID;
        unsigned int m_ID;
        bool m_programCreated{false};
};
#endif
