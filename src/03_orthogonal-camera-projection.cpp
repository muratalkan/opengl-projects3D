#include <GL/freeglut.h>
#include <stdio.h>


// window size
int width, height;

void display() {
	
	glColor3f(0.0, 0.0, 0.0);
	// draw rectangle
	glRectf(-width/2, -height/2, width/2, height/2); // clear background

	// drawing a triangle
	glColor3f(1.0, 1.0, 0.0);
	glBegin(GL_TRIANGLES);
		glVertex2f(0, 150);
		glVertex2f(-120, -120);
		glVertex2f(120, -120);
	glEnd();

	// Resize window to see squares below
	// Resizing changes the viewable area (camera area)
	glColor3f(0, 0, 1);
	glRectf(-400, 300, -440, 340);
	glRectf( 400, 300,  440, 340);
	glRectf(-400, -300, -440, -340);
	glRectf( 400, -300,  440, -340);

	glutSwapBuffers(); // flush (send) all opengl commands in buffer to GPU
}

void onResize(int w, int h) {
	width = w;
	height = h;
	// update the viewport such that it covers the entire window
	glViewport(0, 0, w , h );

	// update projection matrix to specify the camera view area.
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w / 2, w / 2, -h / 2, h / 2, -1, 1);

}

/*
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
}*/

void onTimer(int param) {
	glutTimerFunc(1000, onTimer, 0);
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutCreateWindow("02_orthogonal-camera-projection");
	
	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	// Mouse related Events are registered
	/*glutMouseFunc(onClick);
	glutMotionFunc(onMoveDown);
	glutPassiveMotionFunc(onMove);
	glutMouseWheelFunc(onWheel);

	// Keyboard related Events
	glutSpecialFunc(onSpecialKeyDown);
	glutSpecialUpFunc(onSpecialKeyUp);

	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);*/

	// Timer  setTimeout(fn, period)
	// frame locking. ( 16 ms --> 60 fps )
	 glutTimerFunc(1000, onTimer, 0);
	//glutIdleFunc(display); // no frame lock (as fast as possible)

	glutMainLoop();

	return 0;
}