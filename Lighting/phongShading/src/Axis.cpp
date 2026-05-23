#include <Axis.h>
Axis::Axis(float desiredLength){
	//Generate data for vertices of the form position color
	float vertices[]{
		//x axis
		desiredLength, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
		-desiredLength,0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
		//y axis
		0.0f, desiredLength, 0.0f, 0.0f, 0.0f, 1.0f,
		0.0f, -desiredLength, 0.0f, 0.0f, 0.0f, 1.0f,
		//z axix
		0.0f, 0.0f, desiredLength, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, -desiredLength, 0.0f, 1.0f, 0.0f
	};
	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
       //position attribute
       glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
       glEnableVertexAttribArray(0);
       //color attribute	
       glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
       glEnableVertexAttribArray(1);
       glBindVertexArray(0);
       m_isInitialized = true;
}

void Axis::CleanUp(){
	glDeleteVertexArrays(1, &m_VAO);
	glDeleteBuffers(1, &m_VBO);
}

void Axis::draw(){
	if(!m_isInitialized){
		std::cerr << "Axis::draw(): Axis object not initialized" << std::endl;
		return;
	}
	glBindVertexArray(m_VAO);
	glDrawArrays(GL_LINES, 0, 6);
	glBindVertexArray(0);
}
