/*
 *  SimpleView : reference design
 *  Author: Kevin
 *  Version: 2025-10-06
 */
#ifndef CCUBE_H
#define CCUBE_H

#include <GL/glut.h>
#include "Shape.hpp"
#include "Vector.hpp"

#include "Camera.hpp"
#include "Light.hpp"

class Cube: public Shape {

protected:
	GLfloat vertex[8][3];
	GLint face[6][4];
	GLfloat faceNormal[6][3];
	GLfloat faceColor[6][3];
	GLfloat vertexColor[8][3];
	GLfloat vertexNormal[8][3];
	GLfloat r, g, b;
	GLuint textureID[6];  // Texture ID for each face

public:
	Cube();
	void draw();
	void drawFace(int);
	void setFaceTexture(int faceIndex, GLuint texID);  // Set texture for specific face

	bool isFrontface(int faceindex, Camera camera);
	GLfloat getFaceShade(int faceindex, Light light);
	GLfloat getVertexShade(int vertexindex, Light light);

};

#endif
