#pragma once

#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <gl/glm/glm.hpp>
#include <gl/glm/ext.hpp>
#include <gl/glm/gtc/matrix_transform.hpp>

struct Model;

class Plane
{
private:
    GLuint VAO;
    GLuint VBO, EBO;
    GLuint vCount, fCount;
    glm::vec3 uColor;
    GLuint uMVPLoc;
    GLuint uColorLoc;
    glm::mat4 startPlace;
public:
    Plane(Model* model);
    ~Plane();
    GLvoid SetColor();
    GLvoid DrawShape();
};

