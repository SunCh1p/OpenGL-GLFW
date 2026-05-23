#ifndef AXIS_H
#define AXIS_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

class Axis{
	public:
		Axis(float desiredLength = 0.0f);
		void CleanUp();
		void draw();
	private:
		float m_AxisLength{0.0f};
		unsigned int m_VAO, m_VBO, m_Shader_ID;
		bool m_isInitialized{false};
};
#endif
