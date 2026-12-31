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

static float object_angle = 0;

// Application Global Variables
Camera cam(0, 0, 5, 0, 0, 0.03); // at the origin, looking at -z, speed: 0.1

LightSource applyLight(int lightNo, float amb[3], bool status) {
	return {
		lightNo,
		{ amb[0], amb[1], amb[2], 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		status
	};
}
float dlsAmb[3] = { 0.05f, 0.05f, 0.05f };
float plsAmb[3] = { 0.10f, 0.10f, 0.10f };

LightSource whiteDLS = applyLight(GL_LIGHT0, dlsAmb, true);
LightSource whitePLS = applyLight(GL_LIGHT1, plsAmb, false);

struct ModelEntity {
	const char* dir;
	const char* file;
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float targetSize = 0.0f;
	Model model;
};

struct TextureAsset {
	const char* path;
	Texture texture;
};

struct MaterialPreset {
	const char* name;
	Material material;
};

ModelEntity MODEL_ENTITIES[] = {
	{ "./assets/models/box",        "box.obj",        -3.0f, 0.0f, -3.0f, 0.0f,{} },
	{ "./assets/models/tree/tree1", "tree1.obj",       0.0f, 0.0f, -3.0f, 2.0f,{} },
	{ "./assets/models/car",        "car-formula.obj", 0.0f, 2.0f, -3.0f, 4.0f,{} },
};

TextureAsset TEXTURES[] = {
	{ "./assets/images/texture2.png",{} },
	{ "./assets/images/texture1.jpg",{} },
	{ "./assets/images/texture3.png",{} },
};

MaterialPreset MATERIALS[] = {
	{ "Gold",           Gold },
	{ "PolishedGold",   PolishedGold },
	{ "Bronze",         Bronze },
	{ "PolishedBronze", PolishedBronze },
	{ "Copper",         Copper },
	{ "PolishedCopper", PolishedCopper },
	{ "PolishedSilver", PolishedSilver },
	{ "Chrome",         Chrome },
	{ "Brass",          Brass },
	{ "Pearl",          Pearl },
};

constexpr std::size_t MATERIAL_COUNT = std::size(MATERIALS);
constexpr std::size_t TEXTURE_COUNT = std::size(TEXTURES);
constexpr std::size_t MODEL_COUNT = std::size(MODEL_ENTITIES);

struct CubeVertex { float u, v; float x, y, z; };
struct CubeFace { float nx, ny, nz; CubeVertex v[4]; };
static constexpr CubeFace cubeFaces[6] = {
	// Front
	{ 0,  0,  1,{ { 0.25f, 0.3333f, -1, -1,  1 },{ 0.50f, 0.3333f,  1, -1,  1 },{ 0.50f, 0.6666f,  1,  1,  1 },{ 0.25f, 0.6666f, -1,  1,  1 } } },
	// Back
	{ 0,  0, -1,{ { 0.75f, 0.3333f,  1, -1, -1 },{ 1.00f, 0.3333f, -1, -1, -1 },{ 1.00f, 0.6666f, -1,  1, -1 },{ 0.75f, 0.6666f,  1,  1, -1 } } },
	// Right
	{ 1,  0,  0,{ { 0.50f, 0.3333f,  1, -1,  1 },{ 0.75f, 0.3333f,  1, -1, -1 },{ 0.75f, 0.6666f,  1,  1, -1 },{ 0.50f, 0.6666f,  1,  1,  1 } } },
	// Left
	{ -1,  0,  0,{ { 0.00f, 0.3333f, -1, -1, -1 },{ 0.25f, 0.3333f, -1, -1,  1 },{ 0.25f, 0.6666f, -1,  1,  1 },{ 0.00f, 0.6666f, -1,  1, -1 } } },
	// Top
	{ 0,  1,  0,{ { 0.50f, 0.6666f,  1,  1,  1 },{ 0.50f, 1.0000f,  1,  1, -1 },{ 0.25f, 1.0000f, -1,  1, -1 },{ 0.25f, 0.6666f, -1,  1,  1 } } },
	// Bottom
	{ 0, -1,  0,{ { 0.25f, 0.3333f, -1, -1,  1 },{ 0.50f, 0.3333f,  1, -1,  1 },{ 0.50f, 0.0000f,  1, -1, -1 },{ 0.25f, 0.0000f, -1, -1, -1 } } },
};

enum class TextureEnvMode {
	Replace,
	Modulate
};

struct RenderConfig {
	int currentTex = 0;
	int currentMaterial = 0;
	bool textureEnable = true;
	TextureEnvMode textureMode = TextureEnvMode::Replace;
	float dirLight[3] = { 0.0f, 0.0f, 1.0f };
	float pointLightPos[3] = { 0.0f, 0.0f, -1.0f };
	float pointLightSize = 0.05f;
};
inline RenderConfig renderCfg;

GLenum toGlTextureEnvMode(TextureEnvMode mode) {
	switch (mode) {
	case TextureEnvMode::Modulate:
		return GL_MODULATE;
	case TextureEnvMode::Replace:
	default:
		return GL_REPLACE;
	}
}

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

static void drawCube()
{
	glBegin(GL_QUADS);
	for (const auto& f : cubeFaces) {
		glNormal3f(f.nx, f.ny, f.nz);
		for (const auto& v : f.v) {
			glTexCoord2f(v.u, v.v);
			glVertex3f(v.x, v.y, v.z);
		}
	}
	glEnd();
}

static void loadSceneAssets() {
	for (auto& texAsset : TEXTURES) {
		texAsset.texture.Load(texAsset.path);
	}
	for (auto& item : MODEL_ENTITIES) {
		item.model.Load(item.dir, item.file);
	}
}

static void drawScene() {
	TEXTURES[renderCfg.currentTex].texture.use();
	MATERIALS[renderCfg.currentMaterial].material.use();

	glPushMatrix();
	glTranslatef(3.0f, 0.0f, -3.0f);
	glRotatef(object_angle / 3.0f, 0.0f, 1.0f, 0.0f);
	drawCube();
	glPopMatrix();

	for (auto& item : MODEL_ENTITIES) {
		glPushMatrix();
		glTranslatef(item.x, item.y, item.z);
		glRotatef(object_angle / 3.0f, 0.0f, 1.0f, 0.0f);

		if (item.targetSize > 0.0f && item.model.scale != 0.0f) {
			const float s = item.targetSize / item.model.scale;
			glScalef(s, s, s);
		}

		item.model.render();
		glPopMatrix();
	}
}

void applyLighting(const RenderConfig& cfg)
{
	if (whiteDLS.status) {
		whiteDLS.addDirectionalLS(cfg.dirLight[0], cfg.dirLight[1], cfg.dirLight[2]);
	}

	if (whitePLS.status) {
		glPushMatrix();
		glTranslatef(cfg.pointLightPos[0], cfg.pointLightPos[1], cfg.pointLightPos[2]);
		whitePLS.addPointLS(cfg.pointLightSize);
		glPopMatrix();
	}
}

void applyTextures(const RenderConfig& cfg)
{
	if (!cfg.textureEnable) {
		Texture::off();
		return;
	}

	Texture::on();
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, toGlTextureEnvMode(cfg.textureMode));
}

static void displayScene()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
	cam.LookAt();

	object_angle++;

	applyLighting(renderCfg);
	applyTextures(renderCfg);
	drawScene();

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
	case GLUT_KEY_F1:
		renderCfg.currentTex = (renderCfg.currentTex + 1) % TEXTURE_COUNT;
		break;
	case GLUT_KEY_F2:
		renderCfg.textureMode =
			(renderCfg.textureMode == TextureEnvMode::Replace)
			? TextureEnvMode::Modulate
			: TextureEnvMode::Replace;
		break;
	case GLUT_KEY_F3:
		renderCfg.textureEnable = !renderCfg.textureEnable;
		break;
	case GLUT_KEY_F4:
		renderCfg.currentMaterial = (renderCfg.currentMaterial + 1) % MATERIAL_COUNT;
		std::printf("%s\n", MATERIALS[renderCfg.currentMaterial].name);
		break;
	case GLUT_KEY_F5:
		whitePLS.toggle();
		break;
	case GLUT_KEY_F6:
		whiteDLS.toggle();
		break;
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

	displayScene(); // refresh window.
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

	if (aKey) { cam.Left(); }
	if (dKey) { cam.Right(); }
#endif
	if (wKey) { cam.Forward(); }
	if (sKey) { cam.Backward(); }

	glutPostRedisplay(); // to refresh the window it calls display() function
}
#endif

void Init()
{
	// Load Textures
	loadSceneAssets();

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

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("12_lighting-texture");

	Init();

	glutDisplayFunc(displayScene);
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

	return 0;
}