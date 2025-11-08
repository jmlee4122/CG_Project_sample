#include <iostream>
#include <vector>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <gl/glm/glm.hpp>
#include <gl/glm/ext.hpp>
#include <gl/glm/gtc/matrix_transform.hpp>
#include "callback.h"
#include "extern.h"
#include "Tank.h"
#include "struct.h"
#include "Plane.h"

GLvoid DrawScene() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	for (auto r : nodes) {
		r->pCurr->DrawShape();
	}
	myPlane->DrawShape();
	glutSwapBuffers();
}

GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
	window_w = w;
	window_h = h;
}

GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'q':
		glutLeaveMainLoop();
	}
	glutPostRedisplay();
}

GLvoid SpecialKey(int key, int x, int y) {

	glutPostRedisplay();
}

GLvoid SpecialKeyUp(int key, int x, int y) {

	glutPostRedisplay();
}

GLvoid Timer(int value) {

}