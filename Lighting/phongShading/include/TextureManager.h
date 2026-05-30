#ifndef TEXTURE_MANAGER
#define TEXTURE_MANAGER
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <unordered_map>
#include <string>
#include <filesystem>
#include <iostream>
class TextureManager{
    public:
        TextureManager(){};
        void loadTexture(std::string name, std::string path){
            unsigned int texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);
            //set texture wrapping filter options
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            //load texture1
            int width, height, nrChannels;
            stbi_set_flip_vertically_on_load(true);
            std::filesystem::path cwd{std::filesystem::current_path()};
            std::string pathToTexture{cwd.string()+"/build/"+path};
            unsigned char *data = stbi_load(pathToTexture.c_str(), &width, &height, &nrChannels, 0);
            if(!data){
                std::cerr << "Failed to load texture" << std::endl;
                return;
            } else{
                if(nrChannels == 3){
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
                } else if(nrChannels == 4){
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
                }
                glGenerateMipmap(GL_TEXTURE_2D);
            }
            stbi_image_free(data);
            m_nameToTextureObject[name] = texture;
        }
        bool textureExist(std::string textureName){
            if(m_nameToTextureObject.find(textureName) == m_nameToTextureObject.end()){
                return false;
            }
            return true;
        }
        unsigned int getTexture(std::string textureName){
            return m_nameToTextureObject[textureName];
        }
    private:
        std::unordered_map<std::string, unsigned int> m_nameToTextureObject;
};
#endif
