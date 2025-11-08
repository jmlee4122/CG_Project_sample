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
#include "utils.h"
#include "struct.h"
#include "Tank.h"
#include "Plane.h"

int window_w = 700;
int window_h = 700;
GLuint vertexShader;
GLuint fragmentShader;
GLuint shaderProgramID;
std::vector<Node*> nodes;
std::vector<Model*> myModel;
Model* myPlaneModel;
Plane* myPlane;
glm::mat4 viewMat = glm::lookAt(glm::vec3(100, 50, 100), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
glm::mat4 projMat = glm::perspective(glm::radians(45.0f), float(window_w) / window_h, 0.1f, 500.0f);

void main(int argc, char** argv) //--- 윈도우 출력하고 콜백함수 설정
{
	srand(static_cast<unsigned int>(time(NULL))); // 시드 초기화

	//--- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(window_w, window_h);
	glutCreateWindow("Example1");
	//--- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	glewInit();
	//--- 세이더 읽어와서 세이더 프로그램 만들기: 사용자 정의함수 호출
	make_vertexShaders(); //--- 버텍스 세이더 만들기
	make_fragmentShaders(); //--- 프래그먼트 세이더 만들기
	shaderProgramID = make_shaderProgram(); //--- 세이더 프로그램 만들기

	glEnable(GL_DEPTH_TEST);

	const char* objFiles[] = {
		"tank_bottom.obj", "tank_mid.obj", "tank_top.obj", "tank_barrel.obj" };
	while (myModel.size() < 4) {
		int mCount = myModel.size();
		Model* m = new Model;
		read_obj_file(objFiles[mCount], m);
		print_model_info(m);
		myModel.push_back(m);
	}
	PushToNodes(nodes, myModel);

	myPlaneModel = new Model;
	read_obj_file("plane.obj", myPlaneModel);
	print_model_info(myPlaneModel);
	myPlane = new Plane(myPlaneModel);

	glutDisplayFunc(DrawScene); //--- 출력 콜백 함수
	glutReshapeFunc(Reshape);
	glutKeyboardFunc(Keyboard);
	glutMainLoop();

	for (auto n : nodes) {
		delete n->pCurr;
		delete n;
	}
	for (Model* m : myModel) {
		delete m;
	}
	myModel.clear();

	glDisable(GL_DEPTH_TEST);
}