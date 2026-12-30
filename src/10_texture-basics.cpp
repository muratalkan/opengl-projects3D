/*
Controls:
* Mouse: Look
* WASD: Move
* ESC: Exit
*/

#include <GL/freeglut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "./header_files/texture.h"
#include "./header_files/camera.h"
#include "./header_files/Texture2.h"

#define WINDOW_WIDTH  1024
#define WINDOW_HEIGHT 768
#define HALF_WIDTH (WINDOW_WIDTH >> 1)     
#define HALF_HEIGHT (WINDOW_HEIGHT >> 1)

// Perspective Camera Parameters
#define FOVY 90.0f  // field of view, pitch angle.
#define NEAR_PLANE 0.01f
#define FAR_PLANE  500.0f

// Animation
#define  TIMER_PERIOD  16 // Period for the timer.
#define  TIMER_ON     1     // 0:disable timer, 1:enable timer

// Camera Turn/Move with Mouse
#define  MOUSE        1  // Turn around with mouse
#define  MOUSE_SENSITIVITY  10.0f
#define  INVERT_Y     1  // to invert look, set to -1

#define D2R 0.0174532

/* Global Variables */
bool wKey = false, sKey = false, aKey = false, dKey = false, spaceKey = false;
int  winWidth, winHeight; // current Window width and height
int  halfWidth = HALF_WIDTH, halfHeight = HALF_HEIGHT;
bool mode = true;  // F1 key to toggle drawing mode between GL_LINE and GL_FILL
bool capture = true;  // Middle Mouse button set/unset mouse capture
int  mouseX, mouseY; // current mouse position

// Application Global Variables
Camera cam(0, 0, 0, 0, 0, 0.1); // at the origin, looking at -z, speed: 0.1
Texture pyramidTexture;

static float object_angle = 0;


void circle(int x, int y, int r)
{
#define PI 3.1415
	float angle;
	glBegin(GL_POLYGON);
	for (int i = 0; i < 100; i++)
	{
		angle = 2 * PI * i / 100;
		glVertex2f(x + r * cos(angle), y + r * sin(angle));
	}
	glEnd();
}

void circle_wire(int x, int y, int r)
{
#define PI 3.1415
	float angle;

	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 100; i++)
	{
		angle = 2 * PI * i / 100;
		glVertex2f(x + r * cos(angle), y + r * sin(angle));
	}
	glEnd();
}

// Bitmap font text (2D)
void print(int x, int y, void* font, const char* string, ...)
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

// vectoral 3D text (3D)
void vprint(int x, int y, float size, const char* string, ...) {
	va_list ap;
	va_start(ap, string);
	char str[1024];
	vsprintf_s(str, string, ap);
	va_end(ap);

	glPushMatrix();
	glTranslatef(x, y, 0);
	glScalef(size, size, 1);

	int len, i;
	len = (int)strlen(str);
	for (i = 0; i < len; i++)
	{
		glutStrokeCharacter(GLUT_STROKE_ROMAN, str[i]);
	}
	glPopMatrix();
}

void drawPyramid()
{
	//glBindTexture(GL_TEXTURE_2D, pyramidTexture.id);
	pyramidTexture.use();

	// Front Face
	glBegin(GL_TRIANGLES);
		glTexCoord2f(0, 0);  glVertex3f(-1, 0, 1);
		glTexCoord2f(1, 0); glVertex3f(1, 0, 1);
		glTexCoord2f(0.5, 0.5); glVertex3f(0, 1, 0);
	glEnd();

	// Right Face
	glBegin(GL_TRIANGLES);
		glTexCoord2f(1, 0);  glVertex3f(1, 0, 1);
		glTexCoord2f(1, 1); glVertex3f(1, 0, -1);
		glTexCoord2f(0.5, 0.5); glVertex3f(0, 1, 0);
	glEnd();

	// Back Face
	glBegin(GL_TRIANGLES);
		glTexCoord2f(1, 1);  glVertex3f(1, 0, -1);
		glTexCoord2f(0, 1); glVertex3f(-1, 0, -1);
		glTexCoord2f(0.5, 0.5); glVertex3f(0, 1, 0);
	glEnd();

	// Left Face
	glBegin(GL_TRIANGLES);
		glTexCoord2f(0, 1);  glVertex3f(-1, 0, -1);
		glTexCoord2f(0, 0); glVertex3f(-1, 0, 1);
		glTexCoord2f(0.5, 0.5); glVertex3f(0, 1, 0);
	glEnd();
}

// To display onto window using OpenGL commands
void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
	cam.LookAt();

	// Shader comparisons
	Texture::off();
	glColor3f(0.5, 0.5, 1); // only glColor
	glPushMatrix();
		glTranslatef(0, 0.7, -3);
		glRotatef(object_angle, 0, 1, 0);
		drawPyramid();
	glPopMatrix();

	Texture::on();
	Texture::replace();
	glPushMatrix();
		glTranslatef(0, -0.2, -3);
		glRotatef(object_angle, 0, 1, 0);
		drawPyramid();
	glPopMatrix();

	Texture::modulate();
	glColor3f(0.5, 0.5, 1); // glColor and Texel Color
		glPushMatrix();
		glTranslatef(0, -1.2, -3);
		glRotatef(object_angle, 0, 1, 0);
		drawPyramid();
	glPopMatrix();

	// Texture Filtering
	Texture::replace(); // don't use glColor, just texels.
	// Nearest Neighbour Filtering
	pyramidTexture.minFilter(GL_NEAREST);
	pyramidTexture.magFilter(GL_NEAREST);
	glPushMatrix();
		glTranslatef(-2.5, -0.5, -3);
		glRotatef(object_angle, 0, 1, 0);
		drawPyramid();
	glPopMatrix();

	// Trilinear Filtering
	glPushMatrix();
		pyramidTexture.minFilter(GL_LINEAR_MIPMAP_LINEAR);
		pyramidTexture.magFilter(GL_LINEAR);
		glTranslatef(2.5, -0.5, -3);
		glRotatef(object_angle, 0, 1, 0);
		drawPyramid();
	glPopMatrix();

	glutSwapBuffers();
}

void onKeydown(unsigned char key, int x, int y)
{
	if (key == 27) // exit when ESC is pressed.
		exit(0);

	switch (key)
	{
	case 'w':
	case 'W': wKey = true; break;
	case 's':
	case 'S': sKey = true; break;
	case 'a':
	case 'A': aKey = true; break;
	case 'd':
	case 'D': dKey = true; break;
	case ' ': spaceKey = true; break;
	}

	// glutPostRedisplay(); // to refresh the window it calls display() function
}

void onKeyup(unsigned char key, int x, int y)
{
	if (key == 27)
		exit(0);

	switch (key)
	{
	case 'w':
	case 'W': wKey = false; break;
	case 's':
	case 'S': sKey = false; break;
	case 'a':
	case 'A': aKey = false; break;
	case 'd':
	case 'D': dKey = false; break;
	case ' ': spaceKey = false; break;
	}

	// glutPostRedisplay(); // to refresh the window it calls display() function
}

void onClick(int button, int status, int x, int y)
{
#if MOUSE == 1
	if (button == GLUT_MIDDLE_BUTTON && status == GLUT_DOWN) {
		capture = !capture;
		if (capture) {
			glutSetCursor(GLUT_CURSOR_NONE);
			glutWarpPointer(halfWidth, halfHeight);
			mouseX = halfWidth;
			mouseY = halfHeight;
		}
		else {
			glutSetCursor(GLUT_CURSOR_INHERIT);
		}
	}
#endif

	// glutPostRedisplay(); // to refresh the window it calls display() function
}

void onResize(int w, int h)
{
	winWidth = w;
	winHeight = h;
	halfWidth = w >> 1;
	halfHeight = h >> 1;

	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(FOVY, winWidth * 1.0f / winHeight, NEAR_PLANE, FAR_PLANE);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glClearColor(0, 0, 0, 0);

	display(); // refresh window.
}

void onMove(int x, int y)
{
#if MOUSE == 1
	mouseX = x;
	mouseY = y;
#endif

	// glutPostRedisplay(); // to refresh the window it calls display() function
}

#if TIMER_ON == 1
void onTimer(int v) 
{

	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

	object_angle += 0.2;

#if MOUSE == 1
	if (capture) {
		cam.TurnRightLeft((halfWidth - mouseX) / MOUSE_SENSITIVITY);
		cam.TurnUpDown(INVERT_Y * (halfHeight - mouseY) / MOUSE_SENSITIVITY);
		glutWarpPointer(halfWidth, halfHeight);
	}
#endif

	if (aKey) { cam.Left(); }
	if (dKey) { cam.Right(); }
	if (wKey) { cam.Forward(); }
	if (sKey) { cam.Backward(); }

	glutPostRedisplay(); // display() // to refresh the window it calls display() function
}
#endif

void Init() {
	// Load Textures

	pyramidTexture.Load("./assets/textures/pyramid.bmp");
	Texture::on();  // glEnable(GL_TEXTURE_2D);

	glEnable(GL_DEPTH_TEST);
	// Smoothing shapes
	// glEnable(GL_BLEND);
	// glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

#if MOUSE == 1
	glutWarpPointer(halfWidth, halfHeight);
	glutSetCursor(GLUT_CURSOR_NONE);
#endif 

}

void main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("10_texture-basics");

	Init();

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	// keyboard registration
	glutKeyboardFunc(onKeydown);
	glutKeyboardUpFunc(onKeyup);

	// mouse registration
	glutMouseFunc(onClick);
	glutPassiveMotionFunc(onMove);

#if  TIMER_ON == 1
	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
#endif

	glutMainLoop();
}