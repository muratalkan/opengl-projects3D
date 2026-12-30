/*
Controls:
* Arrow Keys: Move
* Mwheel: Zoom
*/

#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>
#include "camera2d.h"


// Define a camera
Camera2D myCam(0, 0);

// flags for keys
bool upKey = false, downKey = false, leftKey = false, rightKey = false;
bool plusKey = false, minusKey = false;

// Data Structures
struct Color {
	unsigned char r, g, b;
};

struct Transformation {
	float x, y; // position
	float angle; // orientation
	float size;
};

struct Shape {
	Color color;
	Transformation T;
	int type;  // 0: rectangle, 1 : triangle
};

// random shapes
Shape shapes[100];

void init() {
	for (int i = 0; i < 100; i++) {
		// random colors
		// In C: rand() --> 0 - 32K ,  each color is [0, 255]
		shapes[i].color.r = rand() % 256;
		shapes[i].color.g = rand() % 256;
		shapes[i].color.b = rand() % 256;

		// random Transformation
		shapes[i].T.angle = rand() % 360; // [0 - 359]
		shapes[i].T.size = ((rand() % 21) / 10.0) + 0.5; // [0.5 - 2.5]
		shapes[i].T.x = rand() % 2001 - 1000; // [ -1000, 1000 ] 
		shapes[i].T.y = rand() % 2001 - 1000; // [ -1000, 1000 ]

		// random type
		shapes[i].type = rand() % 2;
	}
}

void drawRectangle() {
	glRectf(-30, 20, 30, -20);
}

void drawTriangle() {
	glBegin(GL_TRIANGLES);
		glVertex2f(0, 20);
		glVertex2f(-30, -20);
		glVertex2f(30, -20);
	glEnd();
}

void createShape(Shape& s) {
	glColor3ub(s.color.r, s.color.g, s.color.b);
		glPushMatrix(); // do not use glLoadIdentity() since it cancels the effect of Camera
		// Model Transformations of the current Shape
		glTranslatef(s.T.x, s.T.y, 0);
		glRotatef(s.T.angle, 0, 0, 1);
		glScalef(s.T.size, s.T.size, 1);
	
		if (s.type) {drawRectangle();}
		else {drawTriangle();}
	glPopMatrix();
}

void display() {
	glClearColor(0.3, 0.3, 0.3, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);

	glLoadIdentity();
	// View Transformation : applied to all shapes.
	myCam.lookAt(); // Camera 

	for (int i = 0; i < 100; i++) {
		createShape(shapes[i]);
	}

	glutSwapBuffers();
}

void onResize(int w, int h) {
	glViewport(0, 0, w, h); // use whole window

	// Update Projection Matrix in the Rendering Pipeline
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w / 2.0, w / 2.0, -h / 2.0, h / 2.0, -1, 1);

	glMatrixMode(GL_MODELVIEW);

}

void onWheel(int button, int dir, int x, int y) {
	myCam.zooming(-1.0f * dir / 100.0f);
}

void onSpecialKeyDown(int key, int x, int y) {
	switch (key) {
	case GLUT_KEY_UP: upKey = true; break;
	case GLUT_KEY_DOWN: downKey = true; break;
	case GLUT_KEY_LEFT: leftKey = true; break;
	case GLUT_KEY_RIGHT: rightKey = true; break;
	}
}

void onSpecialKeyUp(int key, int x, int y) {
	switch (key) {
	case GLUT_KEY_UP: upKey = false; break;
	case GLUT_KEY_DOWN: downKey = false; break;
	case GLUT_KEY_LEFT: leftKey = false; break;
	case GLUT_KEY_RIGHT: rightKey = false; break;
	}
}

void onKeyDown(unsigned char key, int x, int y) {
	switch (key) {
		case '+': plusKey = true; break;
		case '-': minusKey = true; break;
	}
}

void onKeyUp(unsigned char key, int x, int y) {
	switch (key) {
		case '+': plusKey = false; break;
		case '-': minusKey = false; break;
	}
}

void gameLoop(int v) 
{
	glutTimerFunc(16, gameLoop,0); // update game parameters (position, etc))
	
	if (upKey) {myCam.forward(2);}
	if (downKey) {myCam.forward(-2);}
	if (leftKey) {myCam.turn(3);}
	if (rightKey) {myCam.turn(-3);}
	if (plusKey) {myCam.zooming(-0.01);}
	if (minusKey) {myCam.zooming(0.01);}

	glutPostRedisplay(); // update rendering
}

int main(int argc, char** argv) 
{
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_MULTISAMPLE);
	glutCreateWindow("05_camera2D-transformation");

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);
	
	/* Mouse related Events are registered */
	//glutPassiveMotionFunc(onMove);
	glutMouseWheelFunc(onWheel);

	/* Keyboard related Events */
	glutSpecialFunc(onSpecialKeyDown);
	glutSpecialUpFunc(onSpecialKeyUp);

	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);

	glutTimerFunc(16, gameLoop,0);
	init();

	glutMainLoop(); // infinite loop, event loop, event dispatcher

	return 0;
}