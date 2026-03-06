#include "RBM.hpp"

#define Pi 3.141592653589793238462643

RBM::RBM() {
	reset();
}

RBM::~RBM() {
}

void RBM::reset() {
	R = 360;
	S = 5;
	T = 25;
	row = R / 5 + 1;
	col = T + 1;
}

// generate the mesh point and normal of rotation surface

void RBM::RotateCurve() {
	if (curve == NULL) {
		printf("Error: No rotation curve set\n");
		return;
	}

	if (curve->nCtrlPts < 2) {
		printf("Error: Curve needs at least 2 control points\n");
		return;
	}

	Point pts[col];
	Vector tangents[col];
	// your code
	// 1. call curve->computeBezPtTan function to fill up pts and tangents
	// 2. rotate curve to generate surface mesh point and normal data and store in Pts and Normal.
	
	curve->computeBezPtsTan(col, pts, tangents);
	GLint rotationSteps = R / S;  // Number of rotation steps
	row = rotationSteps + 1;
	
	for (int i = 0; i <= rotationSteps; i++) {
		// Calculate rotation angle in radians (rotating around Y-axis)
		GLfloat angle = (GLfloat)(i * S) * (Pi / 180.0f);  // Convert degrees to radians
		GLfloat cosAngle = cos(angle);
		GLfloat sinAngle = sin(angle);
		
		for (int j = 0; j < col; j++) {
			// Store the mesh point after rotating around Y-axis
			// Rotation matrix around Y-axis:
			// x' = x*cos(θ) - z*sin(θ)
			// y' = y
			// z' = x*sin(θ) + z*cos(θ)
			Pts[i][j].x = pts[j].x * cosAngle - pts[j].z * sinAngle;
			Pts[i][j].y = pts[j].y;
			Pts[i][j].z = pts[j].x * sinAngle + pts[j].z * cosAngle;
			
			// Rotate the tangent vector similarly for normal calculation
			Vector rotatedTangent;
			rotatedTangent.x = tangents[j].x * cosAngle - tangents[j].z * sinAngle;
			rotatedTangent.y = tangents[j].y;
			rotatedTangent.z = tangents[j].x * sinAngle + tangents[j].z * cosAngle;
			
			// Create radial vector from Y-axis (direction: (x, 0, z) normalized)
			Vector radialVector;
			radialVector.x = pts[j].x;
			radialVector.y = 0;
			radialVector.z = 0;
			radialVector.normalize();
			
			// Normal = tangent cross radial vector
			// This gives us a vector perpendicular to both tangent and radial direction
			Normal[i][j] = rotatedTangent.cross(radialVector);
			Normal[i][j].normalize();
		}
	}
}



void RBM::setRotationCurve(Bezier *curve1)
{
	curve = curve1;
}
