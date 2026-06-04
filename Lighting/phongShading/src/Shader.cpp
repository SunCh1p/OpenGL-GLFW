#include "Shader.h"

Shader::Shader(){
    //place holder, we do nothing here
    m_programCreated = false;
}

void Shader::registerShaderSource(ShaderTypes sType, std::string path){
    m_shaderTypeToPath[sType]=path;
}

void Shader::useShader(){
    glUseProgram(m_ID);
}

void Shader::compileShaders(){
    //create the shader program
    if(m_programCreated){
        glDeleteProgram(m_ID);
    } else {
        m_programCreated = true;
    }
    m_ID = glCreateProgram();
    //for each type of shader, get the source code from disk if it exists
    std::string vertexShaderSource{""}, geometryShaderSource{""}, fragmentShaderSource{""};
    bool vertexShaderFlag{false}, fragmentShaderFlag{false}, geometryShaderFlag{false};
    if(m_shaderTypeToPath.find(ShaderTypes::VERTEX_SHADER) != m_shaderTypeToPath.end()){
        std::ifstream file;
        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try{
            std::cout << m_shaderTypeToPath[ShaderTypes::VERTEX_SHADER] << std::endl;
            file.open(m_shaderTypeToPath[ShaderTypes::VERTEX_SHADER]);
            std::stringstream fileStream;
            fileStream << file.rdbuf();
            file.close();
            vertexShaderSource = fileStream.str();
        } catch (const std::ifstream::failure& e){
            std::cout << "ERROR::VERTEX_SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
            return;
        }
    }
    if(m_shaderTypeToPath.find(ShaderTypes::GEOMETRY_SHADER) != m_shaderTypeToPath.end()){
                std::ifstream file;
        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try{
            file.open(m_shaderTypeToPath[ShaderTypes::GEOMETRY_SHADER]);
            std::stringstream fileStream;
            fileStream << file.rdbuf();
            file.close();
            geometryShaderSource = fileStream.str();
        } catch (const std::ifstream::failure& e){
            std::cout << "ERROR::GEOMETRY_SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
            return;
        }
    }
    if(m_shaderTypeToPath.find(ShaderTypes::FRAGMENT_SHADER) != m_shaderTypeToPath.end()){
                std::ifstream file;
        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try{
            file.open(m_shaderTypeToPath[ShaderTypes::FRAGMENT_SHADER]);
            std::stringstream fileStream;
            fileStream << file.rdbuf();
            file.close();
            fragmentShaderSource = fileStream.str();
        } catch (const std::ifstream::failure& e){
            std::cout << "ERROR::FRAGMENT_SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
            return;
        }
    }
    //for each shader source code that we have, compile it and attach it to the shader program
    unsigned int vertex, geometry, fragment;
    if(vertexShaderSource.length() > 0){
        const char* vShaderCode = vertexShaderSource.c_str();
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        //print errors
        int success;
        char infoLog[512];
        glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(vertex, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILE::VERTEX_SHADERS::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
        glAttachShader(m_ID, vertex);
    }
    if(geometryShaderSource.length() > 0){
        const char* gShaderCode = geometryShaderSource.c_str();
        geometry = glCreateShader(GL_GEOMETRY_SHADER);
        glShaderSource(geometry, 1, &gShaderCode, NULL);
        glCompileShader(geometry);
        //print errors
        int success;
        char infoLog[512];
        glGetShaderiv(geometry, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(geometry, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILE::GEOMETRY_SHADERS::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
        glAttachShader(m_ID, geometry);
    }
    if(fragmentShaderSource.length() > 0){
        const char* fShaderCode = fragmentShaderSource.c_str();
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        //print errors
        int success;
        char infoLog[512];
        glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(fragment, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILE::FRAGMENT_SHADERS::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
        glAttachShader(m_ID, fragment);
    }
    //link shader program and clean up shaders if they exist
    glLinkProgram(m_ID);
    int success;
    char infoLog[512];
    glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
    if(!success){
        glGetProgramInfoLog(m_ID, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        return;
    }
    if(vertexShaderSource.length() > 0){
        glDeleteShader(vertex);
    }
    if(geometryShaderSource.length() > 0){
        glDeleteShader(geometry);
    }
    if(fragmentShaderSource.length() > 0){
        glDeleteShader(fragment);
    }
}


void Shader::setFloat(const std::string& uniformName, const float& v){
	int uniformLoc;
	if(m_stringToUniformID.find(uniformName) == m_stringToUniformID.end()){
		uniformLoc = glGetUniformLocation(m_ID, uniformName.c_str());
		if(uniformLoc == -1){
			std::cerr << uniformName + " shader location not found" << std::endl;
			return;
		}
		m_stringToUniformID[uniformName] = uniformLoc;
	}else{
		uniformLoc = m_stringToUniformID[uniformName];
	}
	
	//set the value of the shader
	GLint currProgramID{0};
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgramID);
	if(currProgramID != m_ID){
		std::cerr << "Must bound correct shader program before attempting to use uniforms" << std::endl;
		return;
	}
	glUniform1f(uniformLoc, v);
}
void Shader::setVec3(const std::string& uniformName, const float& v1, const float& v2, const float& v3){
	int uniformLoc;
	if(m_stringToUniformID.find(uniformName) == m_stringToUniformID.end()){
		uniformLoc = glGetUniformLocation(m_ID, uniformName.c_str());
		if(uniformLoc == -1){
			std::cerr << uniformName + " shader location not found" << std::endl;
			return;
		}
		m_stringToUniformID[uniformName] = uniformLoc;
	}else{
		uniformLoc = m_stringToUniformID[uniformName];
	}
	
	//set the value of the shader
	GLint currProgramID{0};
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgramID);
	if(currProgramID != m_ID){
		std::cerr << "Must bound correct shader program before attempting to use uniforms" << std::endl;
		return;
	}
	glUniform3f(uniformLoc, v1, v2, v3);
}

void Shader::setMat4(const std::string& uniformName, const glm::mat4& mat){ 
	int uniformLoc;
	if(m_stringToUniformID.find(uniformName) == m_stringToUniformID.end()){
		uniformLoc = glGetUniformLocation(m_ID, uniformName.c_str());
		if(uniformLoc == -1){
			std::cerr << uniformName + " shader location not found" << std::endl;
			return;
		}
		m_stringToUniformID[uniformName] = uniformLoc;
	}else {
		uniformLoc = m_stringToUniformID[uniformName];
	}
	
	//set the value of the shader
	GLint currProgramID{0};
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgramID);
	if(currProgramID != m_ID){
		std::cerr << "Must bound correct shader program before attempting to use uniforms" << std::endl;
		return;
	}
	glUniformMatrix4fv(uniformLoc, 1, GL_FALSE, glm::value_ptr(mat));	
}


void Shader::setInt(const std::string& uniformName, const int& val){
	int uniformLoc;
	if(m_stringToUniformID.find(uniformName) == m_stringToUniformID.end()){
		uniformLoc = glGetUniformLocation(m_ID, uniformName.c_str());
		if(uniformLoc == -1){
			std::cerr << uniformName + " shader location not found" << std::endl;
			return;
		}
		m_stringToUniformID[uniformName] = uniformLoc;
	}else {
		uniformLoc = m_stringToUniformID[uniformName];
	}
	
	//set the value of the shader
	GLint currProgramID{0};
	glGetIntegerv(GL_CURRENT_PROGRAM, &currProgramID);
	if(currProgramID != m_ID){
		std::cerr << "Must bound correct shader program before attempting to use uniforms" << std::endl;
		return;
	}
	glUniform1i(uniformLoc, val);	
}

