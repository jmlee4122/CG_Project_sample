#pragma once

#include <iostream>
#include <vector>

class Tank; // forward declaration
struct Node;

struct Vertex {
	float x, y, z;
};

struct Face {
	unsigned int v1, v2, v3;
};

struct Model {
	Vertex* vertices;
	size_t vertex_count;
	Face* faces;
	size_t face_count;
};

struct Node {
	Tank* pCurr;
	Node* pChild = nullptr;
	Node* pParent = nullptr;
};