#include <GL/freeglut.h>
#include <stdio.h>


int width, height; // window width and height


void displayFirstObject() {

	glColor3f(1, 1, 1);
	// draw rectangle
	glRectf(-1, -1, 1, 1); // clear background

	// drawing a triangle
	glColor3f(0.0, 0.0, 1.0);
	glBegin(GL_TRIANGLES);
		glVertex2f(0, 0.5);
		glVertex2f(-0.3, -0.3);
		glVertex2f(0.3, -0.3);
	glEnd();

}

void displaySecondObject() {

	glColor3f(0.8, 0.8, 0.8);
	glRectf(-1, -1, 1, 1); // clear background

	// drawing a quad
	glColor3f(0.0, 0.0, 0.5);
	glBegin(GL_QUADS);
		glVertex2f(0.2, 0.2);
		glVertex2f(-0.2, 0.2);
		glVertex2f(-0.5, -0.3);
		glVertex2f(0.5, -0.3);
	glEnd();

	// drawing lines
	glColor3f(1.0, 1.0, 0.0);
	glBegin(GL_LINES);
		// horizontal line
		glVertex2f(-1.0, 0);
		glVertex2f(1.0, 0);
		// vertical line
		glVertex2f(0, -1.0);
		glVertex2f(0, 1.0);
	glEnd();
}

void display() {

	glViewport(0, 0, width / 2, height / 2);
	displayFirstObject();

	glViewport(width / 2, height / 2, width / 2, height / 2);
	displaySecondObject();

	glutSwapBuffers(); // flush (send) all opengl commands in buffer to GPU
}

void onResize(int w, int h) { // update window width and height
	width = w;
	height = h;
}

void onClick(int button, int state, int x, int y) {
	printf("Click : %d %d (%d %d)\n", button, state, x, y);
}

void onMoveDown(int x, int y) {
	printf("MoveDown : %d %d\n", x, y);
}

void onMove(int x, int y) {
	printf("Move : %d %d\n", x, y);
}

void onWheel(int button, int dir, int x, int y) {
	printf("Wheel: %d\n", dir);
}

void onSpecialKeyDown(int key, int x, int y) {
	printf("SpecialKeyDown: %d\n", key);
	if (key == GLUT_KEY_F1) {
		printf("F1 key is pressed\n");
	}
}

void onSpecialKeyUp(int key, int x, int y) {
	printf("SpecialKeyUp: %d\n", key);
}

void onKeyDown(unsigned char key, int x, int y) {
	printf("ASCII-Key-Down: %c (%d)\n", key, key);
	if (key == 27) {
		exit(0);
	}
}

void onKeyUp(unsigned char key, int x, int y) {
	printf("ASCII-Key-Up: %c (%d)\n", key, key);
}

void onTimer(int param) {
	glutTimerFunc(1000, onTimer, 0);
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutCreateWindow("02_viewport-basics");

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	/* Mouse related Events are registered */
	glutMouseFunc(onClick);
	glutMotionFunc(onMoveDown);
	glutPassiveMotionFunc(onMove);
	glutMouseWheelFunc(onWheel);

	/* Keyboard related Events */
	glutSpecialFunc(onSpecialKeyDown);
	glutSpecialUpFunc(onSpecialKeyUp);

	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);

	// Timer  setTimeout(fn, period)
	// frame locking. ( 16 ms --> 60 fps )
	glutTimerFunc(1000, onTimer, 0);
	//glutIdleFunc(display); // no frame lock (as fast as possible)

	glutMainLoop();

	return 0;
}