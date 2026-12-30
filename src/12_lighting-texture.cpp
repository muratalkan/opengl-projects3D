/*
Controls:
* Mouse: Look
* WASD: Move
* F1: Change Texture
* F2: Change Texture Mode
* F3: Enable/Disable Texture
* F4: Change Texture Material
* F5: Add/Remove Lighting Source
* F6: Enable/Disable Lighting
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
#include "./header_files/Material.h"
#include "./header_files/LightSource.h"
#include "./header_files/Model.h"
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
Camera cam(0, 0, 5, 0, 0, 0.03); // at the origin, looking at -z, speed: 0.1

LightSource whiteDLS = {
	GL_LIGHT0,
	{ 0.05, 0.05, 0.05, 1 },
	{ 1,1,1,1 },
	{ 1,1,1,1 },
	true
};

LightSource whitePLS = {
	GL_LIGHT1,
	{ 0.1, 0.1, 0.1, 1 },
	{ 1,1,1,1 },
	{ 1,1,1,1 },
	false
};

Texture tex[5];

Material mats[] = {
	Gold, PolishedGold  ,Bronze, PolishedBronze, Copper, PolishedCopper, PolishedSilver, Chrome, Brass, Pearl
};

Model box, tree, car;

char matText[][30] = {
	"Gold", "PolishedGold"  ,"Bronze", "PolishedBronze", "Copper", "PolishedCopper", "PolishedSilver", "Chrome", "Brass", "Pearl"
};

int currentTex = 0;
int currentMaterial = 0;
static float object_angle = 0;

bool textureMode = false;
bool textureEnable = true;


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

void cube() 
{

	// Front Face
	glBegin(GL_QUADS);
		glNormal3f(0, 0, 1);
		glTexCoord2f(0.25, 0.3333);
		glVertex3f(-1, -1, 1);
		glTexCoord2f(0.5, 0.3333);
		glVertex3f(1, -1, 1);
		glTexCoord2f(0.5, 0.6666);
		glVertex3f(1, 1, 1);
		glTexCoord2f(0.25, 0.6666);
		glVertex3f(-1, 1, 1);
	glEnd();

	// Back Face
	glBegin(GL_QUADS);
		glNormal3f(0, 0, -1);
		glTexCoord2f(0.75, 0.3333);
		glVertex3f(1, -1, -1);
		glTexCoord2f(1, 0.3333);
		glVertex3f(-1, -1, -1);
		glTexCoord2f(1, 0.6666);
		glVertex3f(-1, 1, -1);
		glTexCoord2f(0.75, 0.6666);
		glVertex3f(1, 1, -1);
	glEnd();

	// Right Face
	glBegin(GL_QUADS);
		glNormal3f(1, 0, 0);
		glTexCoord2f(0.5, 0.3333);
		glVertex3f(1, -1, 1);
		glTexCoord2f(0.75, 0.3333);
		glVertex3f(1, -1, -1);
		glTexCoord2f(0.75, 0.6666);
		glVertex3f(1, 1, -1);
		glTexCoord2f(0.5, 0.6666);
		glVertex3f(1, 1, 1);
	glEnd();

	// Left Face
	glBegin(GL_QUADS);
		glNormal3f(-1, 0, 0);
		glTexCoord2f(0, 0.3333);
		glVertex3f(-1, -1, -1);
		glTexCoord2f(0.25, 0.3333);
		glVertex3f(-1, -1, 1);
		glTexCoord2f(0.25, 0.6666);
		glVertex3f(-1, 1, 1);
		glTexCoord2f(0, 0.6666);
		glVertex3f(-1, 1, -1);
	glEnd();

	// Top Face
	glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord2f(0.5, 0.6666);
		glVertex3f(1, 1, 1);
		glTexCoord2f(0.5, 1);
		glVertex3f(1, 1, -1);
		glTexCoord2f(0.25, 1);
		glVertex3f(-1, 1, -1);
		glTexCoord2f(0.25, 0.6666);
		glVertex3f(-1, 1, 1);
	glEnd();

	// Bottom Face
	glBegin(GL_QUADS);
		glNormal3f(0, -1, 0);
		glTexCoord2f(0.25, 0.3333);
		glVertex3f(-1, -1, 1);
		glTexCoord2f(0.5, 0.3333);
		glVertex3f(1, -1, 1);
		glTexCoord2f(0.5, 0);
		glVertex3f(1, -1, -1);
		glTexCoord2f(0.25, 0);
		glVertex3f(-1, -1, -1);
	glEnd();
}

// To display onto window using OpenGL commands
void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
	cam.LookAt();

	object_angle++;

	if (whiteDLS.status) {
		whiteDLS.addDirectionalLS(0, 0, 1); // L vector
	}

	if (whitePLS.status) {
		glPushMatrix();
			glTranslatef(0, 0, -1);
			whitePLS.addPointLS(0.05);
		glPopMatrix();
	}

	tex[currentTex].use();
	mats[currentMaterial].use();
	glPushMatrix();
		glTranslatef(3, 0, -3);
		//glRotatef(90, 1, 0, 0);
		glRotatef(object_angle/3, 0, 1, 0);
		cube();
	glPopMatrix();

	// Loaded 3D Models
	glPushMatrix();
		glTranslatef(-3, 0, -3);
		//glRotatef(90, 1, 0, 0);
		glRotatef(object_angle/3, 0, 1, 0);
		box.render();
	glPopMatrix();

	glPushMatrix();
		glTranslatef(0, 0, -3);
		glRotatef(object_angle/3, 0, 1, 0);
		float s = 2.0 / tree.scale;
		glScalef(s, s, s);
		tree.render();
	glPopMatrix();

	glPushMatrix();
		glTranslatef(0, 2, -3);
		glRotatef(object_angle/3, 0, 1, 0);
		s = 4.0 / car.scale;
		glScalef(s, s, s);
		car.render();
	glPopMatrix();

	glutSwapBuffers();
}

void onKeydown(unsigned char key, int x, int y)
{
	if (key == 27) // exit when ESC is pressed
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
		case GLUT_KEY_F1: currentTex = (currentTex + 1) % 3; break;
		case GLUT_KEY_F2: {
			textureMode = !textureMode;
			if (textureMode) Texture::modulate();
			else Texture::replace();
		} break;
		case GLUT_KEY_F3: {
			textureEnable = !textureEnable;
			if (textureEnable) Texture::on();
			else Texture::off();
		} break;
		case GLUT_KEY_F4: {
			currentMaterial = (currentMaterial + 1) % 10;
			printf("%s\n", matText[currentMaterial]);
		} break;
		case GLUT_KEY_F5: {
			whitePLS.toggle();
		} break;
		case GLUT_KEY_F6: {
			whiteDLS.toggle();
		} break;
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

void onMove(int x, int y) {
#if MOUSE == 1
	mouseX = x;
	mouseY = y;
#endif

	// glutPostRedisplay(); // to refresh the window it calls display() function
}

#if TIMER_ON == 1
void onTimer(int v) {

	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

#if MOUSE == 1
	if (capture) {
		cam.TurnRightLeft((halfWidth - mouseX) / MOUSE_SENSITIVITY);
		cam.TurnUpDown(INVERT_Y * (halfHeight - mouseY) / MOUSE_SENSITIVITY);
		glutWarpPointer(halfWidth, halfHeight);
	}

	if (aKey) {cam.Left();}
	if (dKey) {cam.Right();}
#endif
	if (wKey) {cam.Forward();}
	if (sKey) {cam.Backward();}

	glutPostRedisplay(); // to refresh the window it calls display() function
}
#endif

void Init() 
{
	// Load Textures
	tex[0].Load("./assets/images/texture2.png");
	tex[1].Load("./assets/images/texture1.jpg");
	tex[2].Load("./assets/images/texture3.png");
	box.Load("./assets/models/box", "box.obj");
	tree.Load("./assets/models/tree/tree1", "tree1.obj");
	car.Load("./assets/models/car", "car-formula.obj");

	Texture::on(); // glEnable(GL_TEXTURE_2D) ;

	// Light Properties
	whiteDLS.init();
	whitePLS.init();

	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_NORMALIZE);
	// Smoothing shapes
	//glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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
	glutCreateWindow("12_lighting-texture");

	Init();

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);
	
	// keyboard registration
	glutKeyboardFunc(onKeydown);
	glutSpecialFunc(onSpecialKeydown);
	glutKeyboardUpFunc(onKeyup);
	//glutSpecialUpFunc(onSpecialKeyup);

	// mouse registration
	glutMouseFunc(onClick);
	glutPassiveMotionFunc(onMove);
	//glutMotionFunc(onMovedownKey);

#if  TIMER_ON == 1
	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
#endif

	glutMainLoop();
}