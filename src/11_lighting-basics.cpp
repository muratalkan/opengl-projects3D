/*
Controls:
* Mouse: Look
* WASD: Move
* F1: Blue Light
* F2: Yellow Light
* F3: White Light
* F4: Directional Light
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
#define  INVERT_Y     1  // to invert look, set to -1
#define  MOUSE_SENSITIVITY  10.0f

#define D2R 0.0174532

/* Global Variables*/
bool wKey = false, sKey = false, aKey = false, dKey = false, spaceKey = false;
int  winWidth, winHeight; // current Window width and height
int  halfWidth = HALF_WIDTH, halfHeight = HALF_HEIGHT;
bool mode = true;  // F1 key to toggle drawing mode between GL_LINE and GL_FILL
bool capture = true;  // Middle Mouse button set/unset mouse capture
int  mouseX, mouseY; // current mouse position

// Application Global Variables

Camera cam(0, 0, 2, 0, 0, 0.1); // at the origin, looking at -z, speed: 0.1
bool blue_light = true, yellow_light = true;
bool white_light = false, dir_light = false;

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

void drawCube() 
{
	// Front Face
	glBegin(GL_QUADS);
		glNormal3f(0, 0, 1);
		glVertex3f(-1, -1, 1);
		glVertex3f(1, -1, 1);
		glVertex3f(1, 1, 1);
		glVertex3f(-1, 1, 1);
	glEnd();

	// Back Face
	glBegin(GL_QUADS);
		glNormal3f(0, 0, -1);
		glVertex3f(-1, -1, -1);
		glVertex3f(1, -1, -1);
		glVertex3f(1, 1, -1);
		glVertex3f(-1, 1, -1);
	glEnd();

	// Right Face
	glBegin(GL_QUADS);
		glNormal3f(1, 0, 0);
		glVertex3f(1, -1, 1);
		glVertex3f(1, -1, -1);
		glVertex3f(1, 1, -1);
		glVertex3f(1, 1, 1);
	glEnd();

	// Left Face
	glBegin(GL_QUADS);
		glNormal3f(-1, 0, 0);
		glVertex3f(-1, -1, 1);
		glVertex3f(-1, -1, -1);
		glVertex3f(-1, 1, -1);
		glVertex3f(-1, 1, 1);
	glEnd();

	// Top Face
	glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glVertex3f(1, 1, 1);
		glVertex3f(1, 1, -1);
		glVertex3f(-1, 1, -1);
		glVertex3f(-1, 1, 1);
	glEnd();

	// Bottom Face
	glBegin(GL_QUADS);
		glNormal3f(0, -1, 0);
		glVertex3f(1, -1, 1);
		glVertex3f(1, -1, -1);
		glVertex3f(-1, -1, -1);
		glVertex3f(-1, -1, 1);
	glEnd();
}

void setupCamera3D() 
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(FOVY, winWidth * 1.0f / winHeight, NEAR_PLANE, FAR_PLANE);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void create3DScene() 
{
	setupCamera3D();
	cam.LookAt();

	// Add Light Source into the scene
	if (blue_light) {
		float L0_position[] = { 0,0,0 , 1 }; //point light source at origin in model coord.
		glPushMatrix();
			glTranslatef(0, 0, -3);
			glRotatef(object_angle, 0, 1, 0);
			glTranslatef(6, 0, 0);
			glLightfv(GL_LIGHT0, GL_POSITION, L0_position);
			glDisable(GL_LIGHTING);
			glColor3f(0, 0, 1); // color of the light source
			glutSolidCube(0.05);
			glEnable(GL_LIGHTING);
		glPopMatrix();
	}

	// Add Light Source into the scene
	if (yellow_light) {
		float L1_position[] = { 0,0,0 , 1 }; //point light source at origin in model coord.
		glPushMatrix();
			glTranslatef(0, 0, -3);
			glRotatef(object_angle, 1, 0, 0);
			glTranslatef(0, 3, 0);
			glLightfv(GL_LIGHT1, GL_POSITION, L1_position);
			glDisable(GL_LIGHTING);
			glColor3f(1, 1, 0); // color of the light source
			glutSolidCube(0.05);
			glEnable(GL_LIGHTING);
		glPopMatrix();
	}

	// Add Light Source into the scene
	if (white_light) {
		float L2_position[] = { 0,0,0 , 1 }; //point light source at origin in model coord.
		glPushMatrix();
			glTranslatef(0, 0, -1);
			glLightfv(GL_LIGHT2, GL_POSITION, L2_position);
			glDisable(GL_LIGHTING);
			glColor3f(1, 1, 1); // color of the light source
			glutSolidCube(0.05);
			//glEnable(GL_LIGHTING);
		glPopMatrix();
	}

	// Directional Light Source from +z to -z, L = (0,0,1), last param = 0 :directional light source
	if (dir_light) {
		float L3_position[] = { 0,0,1 , 0 }; //directional light source in model coord system.
		glLightfv(GL_LIGHT3, GL_POSITION, L3_position);
	}

	//
	// 3D Geometry and Material Properties
	//

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // to display wireframe mode
	float mat_ambient[] = { 1,1,1,1 };
	float mat_diffuse[] = { 1,1,1,1 };
	float mat_specular[] = { 0.9, 0.9, 0.9,1 };
	float mat_shininess = 128;

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);

	// 3D Objects.

	//cube();
	glPushMatrix();
		glTranslatef(0, 0, -3);
		glutSolidSphere(1, 20, 20);
	glPopMatrix();

	//cube();
	glPushMatrix();
		glTranslatef(-4, 0, -3);
		glutSolidTeapot(1);
	glPopMatrix();

	//cube();
	glPushMatrix();
		glTranslatef(4, 0, -3);
		glutSolidCube(1);
	glPopMatrix();

}

// 2D HUD Camera
void setupCamera2D() 
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, 10, -10);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void draw2DHud() 
{
	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);

	setupCamera2D();
	glColor3f(0.5, 0.5, 0.5);
	glRectf(-halfWidth, -halfHeight, halfWidth, -halfHeight + 30);

	glColor3f(1, 1, 0);
	print(-halfWidth + 50, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "F1 (Blue Light) : ");
	print(-halfWidth + 250, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "F2 (Yellow Light) : ");
	print(-halfWidth + 450, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "F3 (White Light) : ");
	print(-halfWidth + 650, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "F4 (Directional Light) : ");

	glColor3f(1, 1, 1);
	print(-halfWidth + 150, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "%s", blue_light ? "ON" : "OFF");
	print(-halfWidth + 350, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "%s", yellow_light ? "ON" : "OFF");
	print(-halfWidth + 550, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "%s", white_light ? "ON" : "OFF");
	print(-halfWidth + 780, -halfHeight + 10, GLUT_BITMAP_HELVETICA_12, "%s", dir_light ? "ON" : "OFF");

	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
}

// To display onto window using OpenGL commands
void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	create3DScene(); // 3D Environment with Lighting
	draw2DHud();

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

void onSpecialKeydown(int key, int x, int y)
{
	switch (key) 
	{
		case GLUT_KEY_F1: {
			blue_light = !blue_light;
			if (blue_light) glEnable(GL_LIGHT0);
			else glDisable(GL_LIGHT0);
		} break;
		case GLUT_KEY_F2: {
			yellow_light = !yellow_light;
			if (yellow_light) glEnable(GL_LIGHT1);
			else glDisable(GL_LIGHT1);
		} break;
		case GLUT_KEY_F3: {
			white_light = !white_light;
			if (white_light) glEnable(GL_LIGHT2);
			else glDisable(GL_LIGHT2);
		} break;
		case GLUT_KEY_F4: {
			dir_light = !dir_light;
			if (dir_light) glEnable(GL_LIGHT3);
			else glDisable(GL_LIGHT3);
		} break;
	}
	
	// glutPostRedisplay(); // to refresh the window it calls display() function
}

void onSpecialKeyup(int key, int x, int y)
{
	switch (key) 
	{
		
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
	display(); // refresh window.
}

void onMove(int x, int y) 
{
#if MOUSE == 1
	mouseX = x;
	mouseY = y;
#endif

	// glutPostRedisplay();	// to refresh the window it calls display() function
}

#if TIMER_ON == 1
void onTimer(int v) 
{
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

	object_angle++;

#if MOUSE == 1
	if (capture) {
		cam.TurnRightLeft((halfWidth - mouseX) / MOUSE_SENSITIVITY);
		cam.TurnUpDown(INVERT_Y * (halfHeight - mouseY) / MOUSE_SENSITIVITY);
		glutWarpPointer(halfWidth, halfHeight);
	}
#endif

	if (aKey) {cam.Left();}
	if (dKey) {cam.Right();}
	if (wKey) {cam.Forward();}
	if (sKey) {cam.Backward();}

	glutPostRedisplay(); // display() // to refresh the window it calls display() function
}
#endif

void Init() 
{

	// Light Sources - blue
	float L0_ambient[] = { 0.0f, 0.0f, 0.05f, 1.0f };
	float L0_diffuse[] = { 0.0f, 0.0f, 1.0f,  1.0f }; 
	float L0_specular[] = { 1.0f, 1.0f, 1.0f,  1.0f };

	glLightfv(GL_LIGHT0, GL_AMBIENT, L0_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, L0_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, L0_specular);

	// Light Sources - yellow
	float L1_ambient[] = { 0.05f, 0.05f, 0.0f, 1.0f };
	float L1_diffuse[] = { 1.0f,  1.0f,  0.0f, 1.0f };
	float L1_specular[] = { 1.0f,  1.0f,  1.0f, 1.0f };

	glLightfv(GL_LIGHT1, GL_AMBIENT, L1_ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, L1_diffuse);
	glLightfv(GL_LIGHT1, GL_SPECULAR, L1_specular);

	// Directional Light source ( +z --> -z ) L : (0,0,1) from vertex to light source
	float L2_ambient[] = { 0.05, 0.05, 0.05, 1 };
	float L2_diffuse[] = { 1, 1, 1, 1 };
	float L2_specular[] = { 1, 1, 1, 1 };

	glLightfv(GL_LIGHT2, GL_AMBIENT, L2_ambient);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, L2_diffuse);
	glLightfv(GL_LIGHT2, GL_SPECULAR, L2_specular);

	glLightfv(GL_LIGHT3, GL_AMBIENT, L2_ambient);
	glLightfv(GL_LIGHT3, GL_DIFFUSE, L2_diffuse);
	glLightfv(GL_LIGHT3, GL_SPECULAR, L2_specular);


	glEnable(GL_LIGHT0); //turn on the light source.
	glEnable(GL_LIGHT1); //turn on the light source.
	// glEnable(GL_LIGHT2); //turn on the light source.
	// glEnable(GL_LIGHT3); //turn on the light source.

	glEnable(GL_LIGHTING);

	float global_ambient[] = { 0.05, 0.05, 0.05, 1 };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

	// Load Textures
	glEnable(GL_DEPTH_TEST);
	// Smoothing shapes
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

#if MOUSE == 1
	glutWarpPointer(halfWidth, halfHeight);
	glutSetCursor(GLUT_CURSOR_NONE);
#endif 
	
	glClearColor(0, 0, 0, 0); // set background state as black
}

void main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("11_lighting-basics");

	Init();

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);
	
	// keyboard registration
	glutKeyboardFunc(onKeydown);
	glutSpecialFunc(onSpecialKeydown);

	glutKeyboardUpFunc(onKeyup);
	glutSpecialUpFunc(onSpecialKeyup);

	// mouse registration
	glutMouseFunc(onClick);
	glutPassiveMotionFunc(onMove);

#if  TIMER_ON == 1
	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
#endif

	glutMainLoop();
}