#include "Plane.h"
#include "struct.h"
#include "utils.h"
#include "extern.h"

Plane::Plane(Model* model) {
	this->vCount = model->vertex_count, this->fCount = model->face_count;
	InitBuffers(VAO, VBO, EBO, model->vertices, model->faces, vCount, fCount);
	SetColor();

	uMVPLoc = glGetUniformLocation(shaderProgramID, "uMVP");
	uColorLoc = glGetUniformLocation(shaderProgramID, "uColor");
}
Plane::~Plane() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}
GLvoid Plane::SetColor() {
	this->uColor = glm::vec3(0.6f, 0.6f, 0.6f);
}
GLvoid Plane::DrawShape() {
	glUseProgram(shaderProgramID);
	glBindVertexArray(VAO);

	glm::mat4 mvp = projMat * viewMat * glm::mat4(1.0);
	glUniformMatrix4fv(uMVPLoc, 1, GL_FALSE, glm::value_ptr(mvp));

	glUniform3fv(uColorLoc, 1, glm::value_ptr(uColor));
	glDrawElements(GL_TRIANGLES, fCount * 3, GL_UNSIGNED_INT, (void*)(0));

	glBindVertexArray(0);
}