#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>


#define D2R 0.017453292

void drawAxes() 
{
	glColor3f(0.4, 0.4, 0.9);
	glBegin(GL_LINES);
		glVertex2f(-400, 0);
		glVertex2f(400, 0);
		glVertex2f(0, 300);
		glVertex2f(0, -300);
	glEnd();
}

void drawSpaceShip() {

	glColor3f(1, 1, 0);
	glBegin(GL_TRIANGLES);
		glVertex2f(0, 30);
		glVertex2f(-20, -20);
		glVertex2f(20, -20);
	glEnd();

	glColor3f(0, 0, 0);
	glRectf(5, 5, -5, -10);
}

void displayObjects() {
	glClearColor(0.3, 0.3, 0.3, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);

	glLoadIdentity();
	glScalef(0.5, 0.5, 1); // Transformation for all objects in the scene.
	drawAxes();

	// SpaceShip Instance #1 at the origin (No model Transformation)
	drawSpaceShip();

	// SpaceShip Instance #2
	glPushMatrix();  // MV = S(0.5, 0.5), save current MV onto the Transformation Matrix Stack
	glTranslatef(100, 100, 0); // MV = MV * Tr(100,100) = S(0.5, 0.5) * Tr(100,100)
	glRotatef(60, 0, 0, 1);  // MV = MV * R(60) = S(0.5, 0.5) * Tr(100,100) * R(60)
	glScalef(2, 2, 1);  // MV = MV * S(2,2) =  S(0.5, 0.5) * Tr(100,100) * R(60) * S(2,2)
	drawSpaceShip();  // v' = MV * v = S(0.5, 0.5) * Tr(100,100) * R(60) * S(2,2) * v
	glPopMatrix(); // MV = S(0.5, 0.5) , restore MV (forward stored MV to next object)


	// SpaceShip Instance #3
	glPushMatrix();  // MV = S(0.5, 0.5)
	glScalef(2, 2, 1); // MV = MV * S(2,2) = S(0.5, 0.5) * S(2, 2)
	glRotatef(60, 0, 0, 1);  // MV = MV * R(60) = S(0.5, 0.5) * S(2, 2) * R(60)
	glTranslatef(100, 100, 0); // MV = MV * Tr(100,100) 
	drawSpaceShip();    //    = MV * R(60) = S(0.5, 0.5) * S(2, 2) * R(60) * Tr(100, 100)
	glPopMatrix();  // MV = S(0.5, 0.5)

	glutSwapBuffers();
}
void onResize(int w, int h) {
	// printf("Resize : %d %d\n", w, h);
	glViewport(0, 0, w, h); // use whole window

	// Update Projection Matrix in the Rendering Pipeline
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w / 2.0, w / 2.0, -h / 2.0, h / 2.0, -1, 1);

	glMatrixMode(GL_MODELVIEW);
}

void onClick(int button, int state, int x, int y) {
	printf("Click : %d %d (%d %d)\n", button, state, x, y);
}

void onMoveDown(int x, int y) {
	// printf("MoveDown : %d %d\n", x, y);
}

void onMove(int x, int y) {
	// printf("Move : %d %d\n", x, y);
}

void onWheel(int button, int dir, int x, int y) {
	printf("Wheel: %d\n", dir);
}

void onSpecialKeyDown(int key, int x, int y) {
	printf("SpecialKeyDown: %d\n", key);
}

void onSpecialKeyUp(int key, int x, int y) {
	printf("SpecialKeyUp: %d\n", key);
}

void onKeyDown(unsigned char key, int x, int y) {
	printf("ASCII-Key-Down: %c (%d)\n", key, key);
}

void onKeyUp(unsigned char key, int x, int y) {
	printf("ASCII-Key-Up: %c (%d)\n", key, key);
}

void gameLoop(int v) 
{
	glutTimerFunc(16, gameLoop, 0);

	glutPostRedisplay(); // update rendering
}

int main(int argc, char** argv) 
{
	glutInit(&argc, argv);
	glutInitWindowSize(1024, 768);
	glutInitDisplayMode(GLUT_DOUBLE);
	glutCreateWindow("04_transformation");

	glutDisplayFunc(displayObjects);
	glutReshapeFunc(onResize);

	/* Mouse related Events are registered */
	glutMouseFunc(onClick);
	glutMotionFunc(onMoveDown);
	//glutPassiveMotionFunc(onMove);
	glutMouseWheelFunc(onWheel);

	/* Keyboard related Events */
	glutSpecialFunc(onSpecialKeyDown);
	glutSpecialUpFunc(onSpecialKeyUp);

	glutKeyboardFunc(onKeyDown);
	glutKeyboardUpFunc(onKeyUp);

	// frame locking. ( 16 ms --> 60 fps )
	glutTimerFunc(16, gameLoop, 0);

	glutMainLoop();

	return 0;
}