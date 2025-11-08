#pragma once

#include <iostream>
#include <vector>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <gl/glm/glm.hpp>
#include <gl/glm/ext.hpp>
#include <gl/glm/gtc/matrix_transform.hpp>

struct Node;
struct Model;
class Plane;

extern GLuint vertexShader;
extern GLuint fragmentShader;
extern GLuint shaderProgramID;
extern int window_w;
extern int window_h;

extern glm::mat4 projMat;
extern glm::mat4 viewMat;

extern std::vector<Node*> nodes;
extern std::vector<Model*> myModel;
extern Model* myPlaneModel;
extern Plane* myPlane;