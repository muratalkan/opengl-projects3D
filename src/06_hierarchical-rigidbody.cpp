/*
Controls:
* A-D: Move
* Arrow Keys: Rotate
* ESC: Exit
*/

#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>
#include "./header_files/Excavator.h"


bool aKey = false, dKey = false;
bool leftKey = false, rightKey = false;
bool upKey = false, downKey = false;

Excavator ex(0, 0, -45, 0, 0, 80);


void drawGround() 
{
	glLineWidth(2);
	glColor3f(0.5, 0.5, 0.5);

	for (int x = -400; x <= 400; x += 10) {
		glBegin(GL_LINES);
		glVertex2f(x, 0);
		glVertex2f(x - 5, -10);
		glEnd();
	}

	glLineWidth(3);
	glBegin(GL_LINES);
	glVertex2f(-400, 0);
	glVertex2f(400, 0);
	glEnd();

	glLineWidth(1);
}

// x and y axis
void drawAxes() {
	glColor3f(0.4, 0.4, 0.9);
	glBegin(GL_LINES);
	glVertex2f(-400, 0);
	glVertex2f(400, 0);
	glVertex2f(0, 300);
	glVertex2f(0, -300);
	glEnd();
}

void display() {
	glClearColor(0.3, 0.3, 0.3, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);

	glLoadIdentity();
	drawAxes();

	glTranslatef(0, -200, 0);   // move ground and excavator 200 pixels down.
	drawGround(); // designed at the origin
	ex.draw();

	glutSwapBuffers();
}

void onResize(int w, int h) {
	// printf("Resize : %d %d\n", w, h);
	glViewport(0, 0, w, h); // use whole window

	// Update Projection Matrix in the Rendering Pipeline
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w / 2.0, w / 2.0, -h / 2.0, h / 2.0, -1, 1);

	glMatrixMode(GL_MODELVIEW); // activate model matrix
}

void onSpecialKeyDown(int key, int x, int y) {
	// printf("SpecialKeyDown: %d\n", key);

	switch (key) 
	{
		case GLUT_KEY_LEFT: leftKey = true; break;
		case GLUT_KEY_RIGHT: rightKey = true; break;
		case GLUT_KEY_DOWN: downKey = true; break;
		case GLUT_KEY_UP: upKey = true; break;
	}
}

void onSpecialKeyUp(int key, int x, int y) {
	// printf("SpecialKeyUp: %d\n", key);

	switch (key) 
	{
		case GLUT_KEY_LEFT: leftKey = false; break;
		case GLUT_KEY_RIGHT: rightKey = false; break;
		case GLUT_KEY_DOWN: downKey = false; break;
		case GLUT_KEY_UP: upKey = false; break;
	}
}

void onKeyDown(unsigned char key, int x, int y) {
	//printf("ASCII-Key-Down: %c (%d)\n", key, key);

	if (key == 27) { exit(0); }

	switch (key) 
	{
		case 'a': aKey = true; break;
		case 'd': dKey = true; break;
	}
}

void onKeyUp(unsigned char key, int x, int y) {
	//printf("ASCII-Key-Up: %c (%d)\n", key, key);
	
	switch (key) 
	{
		case 'a': aKey = false; break;
		case 'd': dKey = false; break;
	}
}

void gameLoop(int v) {
	glutTimerFunc(16, gameLoop, 0);

	if (aKey) { ex.move(-1); ex.rotateWheels(1); }
	if (dKey) { ex.move(1);ex.rotateWheels(-1); }
	if (leftKey) { ex.rotateArm(1); }
	if (rightKey) { ex.rotateArm(-1); }
	if (downKey) { ex.rotateBucket(1); }
	if (upKey) { ex.rotateBucket(-1); }

	glutPostRedisplay();
}

int main(int argc, char** argv) 
{
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_MULTISAMPLE);
	glutCreateWindow("06_hierarchical-rigidbody");

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	/* Keyboard related Events */
	glutSpecialFunc(onSpecialKeyDown);
	glutSpecialUpFunc(onSpecialKeyUp);

	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);

	// Timer  setTimeout(fn, period)
	// frame locking. ( 16 ms --> 60 fps )
	glutTimerFunc(16, gameLoop, 0);

	glutMainLoop();

	return 0;
}