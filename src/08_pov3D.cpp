/*
Controls:
* Mouse: Look
* WASD: Move
* Tab: Switch camera
* ESC: Exit
*/

#include <GL/freeglut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "./header_files/camera.h"


#define WINDOW_WIDTH  1024
#define WINDOW_HEIGHT 768

#define  TIMER_PERIOD  16 // Period for the timer


/* Global Variables */
bool upKey = false, downKey = false, rightKey = false, leftKey = false;
bool wKey = false, sKey = false, aKey = false, dKey = false;
int  winWidth, winHeight; // current Window width and height

Camera cam1 = { 0, 5, 10, 0, 0, 0.1 };
Camera cam2 = { -15, 2, -50, 0, 0, 0.1 };
Camera cams[2] = { cam1, cam2 };

int current = 0;

float object_angle = 0.0f;
float weapon_angle = 0.0f;

const int CENTER_X = 800;
const int CENTER_Y = 400;

int mouseX = 800, mouseY = 400;

int lastX = CENTER_X, lastY = CENTER_Y;
float deltaX = 0.0f, deltaY = 0.0f;
bool firstMouse = true;
bool ignoreNextWarp = false;

Camera cam(0, 5, 5, 0, 0, 1);


void printText3D(const char* string, ...) {
	va_list ap;
	va_start(ap, string);
	char str[1024];
	vsprintf_s(str, string, ap);
	va_end(ap);

	int len, i;
	len = (int)strlen(str);
	for (i = 0; i < len; i++)
	{
		glutStrokeCharacter(GLUT_STROKE_ROMAN, str[i]);
	}
}

void vprint(int x, int y, void* font, const char* string, ...)
{
	va_list ap;
	va_start(ap, string);
	char str[1024];
	vsprintf_s(str, string, ap);
	va_end(ap);

	int len, i;
	glRasterPos2f(x, y);
	len = (int)strlen(str);
	for (i = 0; i < len; i++)
	{
		glutBitmapCharacter(font, str[i]);
	}
}

void drawCameraObject(int i) {
	glColor3f(0.2f, 0.2f, 0.2f);
	glutSolidCube(0.5);

	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireCube(0.5);

	glPushMatrix();
	glTranslated(-0.4, 0.5, 0);
	glScaled(0.002, 0.002, 0.002);
	printText3D("CAM %d", i + 1);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -0.6f);
	glColor3f(0.2f, 0.2f, 0.2f);
	glutSolidCylinder(0.05, 0.4, 10, 2);
	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireCylinder(0.05, 0.4, 10, 2);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -0.6f);
	glScalef(1, 1, -1);
	glColor3f(0.2, 0.2, 0.2);
	glutSolidCone(0.2, 0.4, 10, 4);
	glColor3f(1, 1, 1);
	glutWireCone(0.2, 0.4, 10, 4);
	glPopMatrix();
}

void createWorld(bool showActiveCamera)
{
	// Floor
	glPushMatrix();
	glColor3f(0.5f, 0.5f, 1.0f);
	glBegin(GL_QUADS);
	glVertex3f(-100, 0, -100);
	glVertex3f(100, 0, -100);
	glVertex3f(100, 0, 100);
	glVertex3f(-100, 0, 100);
	glEnd();
	glPopMatrix();

	// Floor Wireframe
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_LINES);
	for (int i = -100; i <= 100; i += 5) {
		glVertex3f(i, 0, -100);
		glVertex3f(i, 0, 100);
		glVertex3f(100, 0, i);
		glVertex3f(-100, 0, i);
	}
	glEnd();
	glPopMatrix();

	// 3D Text
	glPushMatrix();
	glColor3f(1.0, 1.0, 0.0);
	glTranslatef(-50, 5, -100);
	glScalef(0.1, 0.1, 0.1);
	printText3D("OpenGL 3D");
	glPopMatrix();

	// Draw Sphere (radius: 4 & resolution: 20, 20)
	glPushMatrix();
	glTranslatef(-10, 5, -10);
	glRotatef(object_angle / 2, 1, 0, 0);
	glScalef(1.3, 1, 1);
	glColor3f(0.0f, 0.0f, 0.0f);
	glutSolidSphere(4, 20, 20);
	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireSphere(4, 20, 20);
	glPopMatrix();

	// Draw Cone (base radius: 5 & height: 15 & resolution: 10, 10 & looking at +z axis by default)
	glPushMatrix();
	glTranslatef(10, 0, -10);
	glRotatef(-90, 1, 0, 0);
	glColor3f(1.0, 1.0, 0.0);
	glutSolidCone(5, 15, 20, 20);
	glColor3f(0.0, 0.0, 1.0);
	glutWireCone(5, 15, 20, 20);
	glPopMatrix();

	// Draw Cube
	glPushMatrix();
	glTranslatef(5, 5, -20);
	glScalef(2.5, 10, 2.5);
	glColor3f(1.0, 1.0, 1.0);
	glutSolidCube(1);
	glColor3f(0.0, 0.0, 0.0);
	glutWireCube(1);
	glPopMatrix();

	// Draw Torus (inner radius: 1 & outer radius: 3 & resolution: 20, 20)
	glPushMatrix();
	glTranslatef(-10.0f, 10.0f, -20.0f);
	glRotatef(45, 1, 0, 0);
	glColor3f(1.0, 1.0, 0.0);
	glutSolidTorus(1, 3.0, 30, 30);
	glColor3f(0.0, 0.0, 0.8);
	glutWireTorus(1, 3.0, 30, 30);
	glPopMatrix();

	// Draw Cylinder (base radius: 1 & height: 2 & resolution: 20, 20)
	glPushMatrix();
	glTranslatef(10, 10, -20);
	glRotatef(45, 1, 0, 0);
	glColor3f(0.0, 1.0, 0.0);
	glutSolidCylinder(1, 2, 20, 20);
	glColor3f(0.0, 0.0, 0.0);
	glutWireCylinder(1, 2, 20, 20);
	glPopMatrix();

	// Draw 3D Circle/Cone (cone with height is 0)
	glPushMatrix();
	glTranslatef(0, 5, -10);
	glRotatef(45, 1, 0, 0);
	glColor3f(0.0, 0.0, 0.6);
	glutSolidCone(2, 0, 6, 6);
	glColor3f(1.0, 1.0, 0.0);
	glutWireCone(2, 0, 6, 6);
	glPopMatrix();

	// Draw Teapot
	glPushMatrix();
	// World Transformation
	glTranslatef(6, 8, 1);
	glRotatef(object_angle, 0, 1, 0);
	// Model Coordinate
	glColor3f(1.0, 1.0, 1.0);
	glutSolidTeapot(1);
	glColor3f(0.0, 0.0, 1.0);
	glutWireTeapot(1);
	glPopMatrix();

	// Draw 3D Teacup
	glPushMatrix();
	glTranslatef(0, 8, 1);
	glRotatef(object_angle, 0, 1, 0);
	glColor3f(1.0, 1.0, 1.0);
	glutSolidTeacup(2);
	glColor3f(0.0, 0.0, 1.0);
	glutWireTeacup(2);
	glPopMatrix();

	// Draw 3D Teaspoon
	glPushMatrix();
	glTranslatef(-6, 8, 1);
	glRotatef(-90, 1, 0, 0);
	glRotatef(object_angle, 0, 0, 1);
	glColor3f(1.0, 1.0, 1.0);
	glutSolidTeaspoon(3);
	glColor3f(0.0, 0.0, 1.0);
	glutWireTeaspoon(3);
	glPopMatrix();

	// Draw Cams
	for (int i = 0; i < 2; i++) {
		if (current != i || showActiveCamera) {
			glPushMatrix();
			glTranslatef(cams[i].x, cams[i].y, cams[i].z);
			glRotatef(cams[i].yaw, 0, 1, 0);
			drawCameraObject(i);
			glPopMatrix();
		}
	}
}

void drawCrosshair()
{
	float aspect = (winHeight > 0) ? (float)winWidth / (float)winHeight : 1.0f;
	//printf("aspect: %.4f (winWidth: %d, winHeight: %d)\n", aspect, winWidth, winHeight);

	float crosshair_gap = 0.022f;
	float crosshair_size = 0.044f;
	float gx = crosshair_gap / aspect;
	float sx = (crosshair_gap + crosshair_size) / aspect;

	glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT | GL_CURRENT_BIT);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glLineWidth(2.0f);
	glColor3f(0.0f, 1.0f, 0.0f);

	glBegin(GL_LINES);
	glVertex2f(-sx, 0.0f);
	glVertex2f(-gx, 0.0f);
	glVertex2f(gx, 0.0f);
	glVertex2f(sx, 0.0f);
	glVertex2f(0.0f, -crosshair_gap - crosshair_size);
	glVertex2f(0.0f, -crosshair_gap);
	glVertex2f(0.0f, crosshair_gap);
	glVertex2f(0.0f, crosshair_gap + crosshair_size);
	glEnd();

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);

	glPopAttrib();
}

void drawWeapon()
{
	glPushMatrix();
	glTranslatef(0.4f, -0.5f, -1.0f);
	glColor3f(0.2f, 0.2f, 0.2f);
	glutSolidCylinder(0.05, 0.4, 10, 2);
	glColor3f(1.0f, 1.0f, 1.0f);
	glutWireCylinder(0.05, 0.4, 10, 2);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.4f, -0.5f, -1.2f);
	glRotatef(weapon_angle, 0, 0, 1);
	glScalef(0.05f, 0.05f, 0.05f);
	glColor3f(0.2, 0.2, 0.2);
	glutSolidSphere(4, 20, 20);
	glColor3f(1, 1, 1);
	glutWireSphere(4, 20, 20);
	glPopMatrix();
}

void viewFirstPerson()
{
	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, winWidth * 1.0 / winHeight, 0.1, 1000);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	drawWeapon(); // Weapon model is in View Coordinate System

	glLoadIdentity();
	cams[current].LookAt(); // To map from World Coordinate to View Coordinate System.
	createWorld(false);

	drawCrosshair();
}

void drawHUD()
{
	// 2D HUD
	glDisable(GL_DEPTH_TEST);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-winWidth / 2.0, winWidth / 2.0, -winHeight / 2, winHeight / 2, 0, 100);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glColor3f(0.5, 0.5, 0.5);
	glRectf(-winWidth / 2, -winHeight / 2, winWidth / 2, -winHeight / 2 + 40);

	glColor3f(1, 1, 1);
	vprint(-winWidth / 2 + 250, -winHeight / 2 + 15, GLUT_BITMAP_9_BY_15,
		"Camera %d : [%1.1f %1.1f %1.1f] Yaw : [ %1.1f ] Pitch : [ %1.1f ]", current + 1,
		cams[current].x, cams[current].y, cams[current].z,
		cams[current].yaw, cams[current].pitch);
	vprint(-winWidth / 2 + 1200, -winHeight / 2 + 15, GLUT_BITMAP_9_BY_15,
		"w: Forward s: Backward a: Left d: Right");
}

void createMinimap()
{
	// Save current viewport and render states
	GLint oldViewport[4];
	glGetIntegerv(GL_VIEWPORT, oldViewport);

	glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT | GL_CURRENT_BIT);

	float mapSize = (winWidth < winHeight ? winWidth : winHeight) / 4;
	float margin = 10.0f;
	float mapX = margin;
	float mapY = winHeight - mapSize - margin;

	glViewport(mapX, mapY, mapSize, mapSize);
	glEnable(GL_DEPTH_TEST);
	glClear(GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(-20, 20, -20, 20, 0, 1000);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glRotatef(90, 1, 0, 0);
	glTranslatef(-cams[current].x, -200.0f, -cams[current].z);
	createWorld(true);

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	// minimap border

	glClear(GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glLineWidth(2.0f);
	glColor3f(1.0f, 1.0f, 1.0f);

	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.995f, -0.995f);
	glVertex2f(0.995f, -0.995f);
	glVertex2f(0.995f, 0.995f);
	glVertex2f(-0.995f, 0.995f);
	glEnd();

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	//glMatrixMode(GL_MODELVIEW);
	//glLoadIdentity();

	// Restore saved states and viewport
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();

	glViewport(oldViewport[0], oldViewport[1], oldViewport[2], oldViewport[3]);
}

void display()
{
	glClearColor(0, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glViewport(0, 0, winWidth, winHeight); // Entire window
	viewFirstPerson();
	drawHUD();

	glViewport(5, 563, 200, 200); // Minimap Area
	createMinimap();

	glutSwapBuffers();
}

void onKeydown(unsigned char key, int x, int y)
{
	if (key == 27) // exit when ESC is pressed.
		exit(0);

	if (key == '\t') { current = 1 - current; }

	switch (key)
	{
	case 'w':
	case 'W': wKey = true; break;
	case 'a':
	case 'A': aKey = true; break;
	case 's':
	case 'S': sKey = true; break;
	case 'd':
	case 'D': dKey = true; break;
	}

	glutPostRedisplay(); // to refresh the window it calls display() function
}

void onKeyup(unsigned char key, int x, int y)
{
	if (key == 27)
		exit(0);

	switch (key)
	{
	case 'w':
	case 'W': wKey = false; break;
	case 'a':
	case 'A': aKey = false; break;
	case 's':
	case 'S': sKey = false; break;
	case 'd':
	case 'D': dKey = false; break;
	}

	glutPostRedisplay(); // to refresh the window it calls display() function
}

void onSpecialKeydown(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP: upKey = true; break;
	case GLUT_KEY_DOWN: downKey = true; break;
	case GLUT_KEY_LEFT: leftKey = true; break;
	case GLUT_KEY_RIGHT: rightKey = true; break;
	}

	glutPostRedisplay(); // to refresh the window it calls display() function
}

void onSpecialKeyup(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP: upKey = false; break;
	case GLUT_KEY_DOWN: downKey = false; break;
	case GLUT_KEY_LEFT: leftKey = false; break;
	case GLUT_KEY_RIGHT: rightKey = false; break;
	}

	glutPostRedisplay(); // to refresh the window it calls display() function
}

void onResize(int w, int h)
{
	winWidth = w;
	winHeight = h;
}

void onTimer(int v)
{
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

	object_angle = object_angle + 1;
	weapon_angle = weapon_angle + 5;

	if (wKey) {
		cams[current].Forward();
		if (cams[current].y < 1.0) cams[current].Backward();
	}
	if (sKey) {
		cams[current].Backward();
		if (cams[current].y < 1.0) cams[current].Forward();
	}

	if (aKey) {
		cams[current].Left();
	}
	if (dKey) {
		cams[current].Right();
	}


	float yawDiff = (800 - mouseX) / 10.0f;
	float pitchDiff = (mouseY - 400) / 10.0f;
	cams[current].TurnRightLeft(yawDiff);
	cams[current].TurnUpDown(-pitchDiff);

	glutWarpPointer(800, 400); // set cursor position to 800,400

	glutPostRedisplay(); // to refresh the window it calls display() function
}

void onMove(int x, int y) {
	mouseX = x;
	mouseY = y;

	// printf("%d %d\n", x, y);
}

void init() {
	glEnable(GL_DEPTH_TEST);

	glutWarpPointer(800, 400); // default position
	glutSetCursor(GLUT_CURSOR_NONE); // hide cursor
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("08_pov3D");

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	// keyboard registration
	glutKeyboardFunc(onKeydown);
	glutSpecialFunc(onSpecialKeydown);

	glutKeyboardUpFunc(onKeyup);
	glutSpecialUpFunc(onSpecialKeyup);

	glutPassiveMotionFunc(onMove);

	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

	init();

	glutMainLoop();

	return 0;
}