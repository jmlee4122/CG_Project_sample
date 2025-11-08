#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <gl/glm/glm.hpp>
#include <gl/glm/ext.hpp>
#include <gl/glm/gtc/matrix_transform.hpp>
#include "Tank.h"
#include "utils.h"
#include "extern.h"
#include "struct.h"

Tank::Tank(Model* model, int i) { // i = 0 bottom, 1 = mid ...
	this->vCount = model->vertex_count, this->fCount = model->face_count;
	this->modelMat = glm::mat4(1.0);
	InitBuffers(VAO, VBO, EBO, model->vertices, model->faces, vCount, fCount);
	SetLevel(i);
	SetColor();

	uMVPLoc = glGetUniformLocation(shaderProgramID, "uMVP");
	uColorLoc = glGetUniformLocation(shaderProgramID, "uColor");
}

Tank::~Tank() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

void Tank::SetLevel(int i) {
	if (i == 0) this->level = "bottom";
	else if (i == 1) this->level = "mid";
	else if (i == 2) this->level = "top";
	else if (i == 3) this->level = "barrel";
}

void Tank::SetColor() {
	if (level == "bottom") this->uColor = glm::vec3(0.1f, 0.1f, 0.1f);
	else if (level == "mid") this->uColor = glm::vec3(0.2f, 0.2f, 0.2f);
	else if (level == "top") this->uColor = glm::vec3(0.3f, 0.3f, 0.3f);
	else if (level == "barrel") this->uColor = glm::vec3(0.4f, 0.4f, 0.4f);
}

GLvoid Tank::DrawShape() {
	glUseProgram(shaderProgramID);
	glBindVertexArray(VAO);

	glm::mat4 mvp = projMat * viewMat * modelMat;
	glUniformMatrix4fv(uMVPLoc, 1, GL_FALSE, glm::value_ptr(mvp));
	glUniform3fv(uColorLoc, 1, glm::value_ptr(uColor));
	glDrawElements(GL_TRIANGLES, fCount * 3, GL_UNSIGNED_INT, (void*)(0));
	glBindVertexArray(0);
}