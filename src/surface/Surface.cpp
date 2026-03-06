/*
 *  SimpleView : reference design
 *  Author: Kevin
 *  Version: 2025-11-07 (update)
 */
#include "Surface.hpp"

extern RenderMode renderMode;

Surface::Surface() {
	reset();
}

void Surface::reset() {
	row = 0;
	col = 0;
}

void Surface::drawSurface() {

	switch (renderMode) {
	case WIRE:
		for (int j = 0; j < col-1; j++) {
			for (int i = 0; i < row-1; i++) {
				glBegin(GL_LINE_LOOP);
				glVertex3f(Pts[i][j].x, Pts[i][j].y, Pts[i][j].z);
				glVertex3f(Pts[i + 1][j].x, Pts[i + 1][j].y, Pts[i + 1][j].z);
				glVertex3f(Pts[i + 1][j + 1].x, Pts[i + 1][j + 1].y, Pts[i + 1][j + 1].z);
				glVertex3f(Pts[i][j+1].x, Pts[i][j+1].y, Pts[i][j+1].z);
				glEnd();
			}
		}
		break;
	case CONSTANT:
	case FLAT:
		glPolygonMode(GL_FRONT, GL_FILL);
		glPolygonMode(GL_BACK, GL_LINE);
		glShadeModel(GL_FLAT);
		for (int j = 0; j < col-1; j++) {
			for (int i = 0; i < row-1; i++) {
				glBegin(GL_QUADS);
				glNormal3f(Normal[i][j].x, Normal[i][j].y, Normal[i][j].z);
				glVertex3f(Pts[i][j].x, Pts[i][j].y, Pts[i][j].z);
				glVertex3f(Pts[i + 1][j].x, Pts[i + 1][j].y, Pts[i + 1][j].z);
				glVertex3f(Pts[i + 1][j + 1].x, Pts[i + 1][j + 1].y, Pts[i + 1][j + 1].z);
				glVertex3f(Pts[i][j+1].x, Pts[i][j+1].y, Pts[i][j+1].z);
				glEnd();
			}
		}
		break;
	case SMOOTH:
		glPolygonMode(GL_FRONT, GL_FILL);
		glPolygonMode(GL_BACK, GL_LINE);
		glShadeModel(GL_SMOOTH);
		for (int j = 0; j < col-1; j++) {
			for (int i = 0; i < row-1; i++) {
				glBegin(GL_QUADS);
				glNormal3f(Normal[i][j].x, Normal[i][j].y, Normal[i][j].z);
				glVertex3f(Pts[i][j].x, Pts[i][j].y, Pts[i][j].z);
				glNormal3f(Normal[i + 1][j].x, Normal[i + 1][j].y, Normal[i + 1][j].z);
				glVertex3f(Pts[i + 1][j].x, Pts[i + 1][j].y, Pts[i + 1][j].z);
				glNormal3f(Normal[i + 1][j + 1].x, Normal[i + 1][j + 1].y, Normal[i + 1][j + 1].z);
				glVertex3f(Pts[i + 1][j + 1].x, Pts[i + 1][j + 1].y, Pts[i + 1][j + 1].z);
				glNormal3f(Normal[i][j+1].x, Normal[i][j+1].y, Normal[i][j+1].z);
				glVertex3f(Pts[i][j+1].x, Pts[i][j+1].y, Pts[i][j+1].z);
				glEnd();
			}
		}
		break;
	case PHONE:
		// GLSL Phong shading - relies on shaders to compute lighting
		glPolygonMode(GL_FRONT, GL_FILL);
		glPolygonMode(GL_BACK, GL_LINE);
		glShadeModel(GL_SMOOTH);
		glEnable(GL_LIGHTING);
		for (int j = 0; j < col-1; j++) {
			for (int i = 0; i < row-1; i++) {
				glBegin(GL_QUADS);
				glNormal3f(Normal[i][j].x, Normal[i][j].y, Normal[i][j].z);
				glVertex3f(Pts[i][j].x, Pts[i][j].y, Pts[i][j].z);
				glNormal3f(Normal[i + 1][j].x, Normal[i + 1][j].y, Normal[i + 1][j].z);
				glVertex3f(Pts[i + 1][j].x, Pts[i + 1][j].y, Pts[i + 1][j].z);
				glNormal3f(Normal[i + 1][j + 1].x, Normal[i + 1][j + 1].y, Normal[i + 1][j + 1].z);
				glVertex3f(Pts[i + 1][j + 1].x, Pts[i + 1][j + 1].y, Pts[i + 1][j + 1].z);
				glNormal3f(Normal[i][j+1].x, Normal[i][j+1].y, Normal[i][j+1].z);
				glVertex3f(Pts[i][j+1].x, Pts[i][j+1].y, Pts[i][j+1].z);
				glEnd();
			}
		}
		break;

	case TEXTURE:
		glPolygonMode(GL_FRONT, GL_FILL);
		glPolygonMode(GL_BACK, GL_LINE);
		glShadeModel(GL_SMOOTH);
		for (int j = 0; j < col-1; j++) {
			for (int i = 0; i < row-1; i++) {
				glBegin(GL_QUADS);
				glNormal3f(Normal[i][j].x, Normal[i][j].y, Normal[i][j].z);
				glTexCoord2f((GLfloat)i/(row-1), (GLfloat)j/(col-1));
				glVertex3f(Pts[i][j].x, Pts[i][j].y, Pts[i][j].z);
				glNormal3f(Normal[i + 1][j].x, Normal[i + 1][j].y, Normal[i + 1][j].z);
				glTexCoord2f((GLfloat)(i+1)/(row-1), (GLfloat)j/(col-1));
				glVertex3f(Pts[i + 1][j].x, Pts[i + 1][j].y, Pts[i + 1][j].z);
				glNormal3f(Normal[i + 1][j + 1].x, Normal[i + 1][j + 1].y, Normal[i + 1][j + 1].z);
				glTexCoord2f((GLfloat)(i+1)/(row-1), (GLfloat)(j+1)/(col-1));
				glVertex3f(Pts[i + 1][j + 1].x, Pts[i + 1][j + 1].y, Pts[i + 1][j + 1].z);
				glNormal3f(Normal[i][j+1].x, Normal[i][j+1].y, Normal[i][j+1].z);
				glTexCoord2f((GLfloat)i/(row-1), (GLfloat)(j+1)/(col-1));
				glVertex3f(Pts[i][j+1].x, Pts[i][j+1].y, Pts[i][j+1].z);
				glEnd();
			}
		}
		break;
	}
}

void Surface::draw() {
	glPushMatrix();
	ctmMultiply();
	glScalef(s * 0.01, s * 0.01, s * 0.01);		// to shrink the object to size of viewable
	drawSurface();
	glPopMatrix();
}

