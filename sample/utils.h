#pragma once

#include <iostream>
#include <vector>
#include <gl/glew.h>
#include <gl/freeglut.h>

struct Node;
struct Model;
struct Vertex;
struct Face;

void read_newline(char* str);
void read_obj_file(const char* filename, Model* model);
void print_model_info(const Model* model);
char* filetobuf(const char* file);
void make_vertexShaders();
void make_fragmentShaders();
GLuint make_shaderProgram();
void InitBuffers(GLuint& VAO, GLuint& VBO, GLuint& EBO,
	Vertex* vData, Face* fData, size_t vCount, size_t fCount);

void PushToNodes(std::vector<Node*>& nodes, std::vector<Model*>& myModel);
Node* MakeNode(Model* myModel, int i);
void ConnectNode(std::vector<Node*>& nodes);