#include <GL/freeglut.h>
#include <stdio.h>

int counter = 0;

void display() {
	printf("Paint/Display Event\n");
}
void onResize(int w, int h) {
	printf("Resize : %d %d\n", w, h);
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
	printf("Counter : %d\n", counter++);
}
int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutCreateWindow("01_freeglut-basics");
	
	glutDisplayFunc(display);
	glutReshapeFunc(onResize);
	/* Mouse related Events are registered */
	glutMouseFunc(onClick);
	glutMotionFunc(onMoveDown);
	glutPassiveMotionFunc(onMove);
	glutMouseWheelFunc(onWheel);a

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