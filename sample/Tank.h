#pragma once

#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/glm/glm.hpp>

struct Model;

class Tank
{
public:
    Tank(Model* model, int i);
    ~Tank();
    void SetLevel(int i);
    void SetColor();
    GLvoid DrawShape();

private:
    GLuint VAO;
    GLuint VBO, EBO;
    GLuint vCount, fCount;
    glm::vec3 uColor;
    GLuint uMVPLoc;
    GLuint uColorLoc;
    glm::mat4 modelMat;
    const char* level;
};

