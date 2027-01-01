/*
Controls:
* Mouse: Look
* WASD: Move
* Mouse1: Spawn Model
* Mouse2: Preview Model
* Mouse3: Set/Unset Cursor
* Tab: Change Model
* R: Rotate Model
*/


#include <GL/freeglut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include <filesystem>
#include "./header_files/texture.h"
#include "./header_files/camera.h"
#include "./header_files/LightSource.h"
#include "./header_files/Material.h"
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
bool wKey = false, sKey = false, aKey = false, dKey = false;
int  winWidth, winHeight; // current Window width and height
int  halfWidth = HALF_WIDTH, halfHeight = HALF_HEIGHT;
bool mode = true;  // F1 key to toggle drawing mode between GL_LINE and GL_FILL
bool capture = true;  // Middle Mouse button set/unset mouse capture
int  mouseX, mouseY; // current mouse position

bool mouseDown = false, rightClick = true;
bool modelsLoaded = false;
bool texturesLoaded = false;

static float model_angle = 0;
static float icon_angle = 0;

// Application Global Variables
Camera cam(0, 1.5, 0, 0, 0, 0.1); // at the origin, looking at -z, speed: 0.1
int current = 0;

Texture groundTexture;
const std::string groundTexture_fileLocation = "./assets/textures";
const std::string groundTexture_fileName = "grid_texture.png";

const std::string models_fileLocation = "./assets/models/";
const std::string models_fileName = "models.cfg";

LightSource createLightSource(
	int lightNo,
	const float(&ambient)[3],
	const float(&diffuse)[3],
	const float(&specular)[3],
	bool status
) {
	return {
		lightNo,
		{ ambient[0], ambient[1], ambient[2], 1.0f },
		{ diffuse[0], diffuse[1], diffuse[2], 1.0f },
		{ specular[0], specular[1], specular[2], 1.0f },
		status
	};
}

constexpr float lsAmbient[3] = { 0.1f, 0.1f, 0.1f };
constexpr float lsDiffuse[3] = { 0.8f, 0.8f, 0.8f };
constexpr float lsSpecular[3] = { 0.1f, 0.1f, 0.1f };

LightSource whiteLS1 = createLightSource(GL_LIGHT0, lsAmbient, lsDiffuse, lsSpecular, true);
LightSource whiteLS2 = createLightSource(GL_LIGHT1, lsAmbient, lsDiffuse, lsSpecular, true);

struct ModelWrapper {
	float scale3D = 1.0f;
	float scale2D = 1.0f;
	float translateY3D = 0.0f;
	float translateY2D = 0.0f;
	std::unique_ptr<Model> model;

	ModelWrapper() = default;
	ModelWrapper(float pScale3D, float pScale2D, std::unique_ptr<Model> pModel, float pY3D, float pY2D)
		: scale3D(pScale3D), scale2D(pScale2D), translateY3D(pY3D), translateY2D(pY2D), model(std::move(pModel)) {
	}

	ModelWrapper(const ModelWrapper&) = delete;
	ModelWrapper& operator=(const ModelWrapper&) = delete;
	ModelWrapper(ModelWrapper&&) = default;
	ModelWrapper& operator=(ModelWrapper&&) = default;

	void draw3D() const {
		if (!model) return;
		glPushMatrix();
		glTranslatef(0, translateY3D, 0);
		glScalef(scale3D, scale3D, scale3D);
		model->render();
		glPopMatrix();
	}

	void draw2D() const {
		if (!model) return;
		glPushMatrix();
		glTranslatef(0, translateY2D, 0);
		glScalef(scale2D, scale2D, scale2D);
		model->render();
		glPopMatrix();
	}
};
std::vector<ModelWrapper> models;

class Object3D {
public:
	size_t modelIndex = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	float angle = 0.0f;
	float scale = 1.0f;
	float fallspeed = 0.0f;

	Object3D() = default;
	Object3D(float px, float py, float pz, float pangle, size_t pModelIndex)
		: modelIndex(pModelIndex), x(px), y(py), z(pz), angle(pangle) {
	}

	void falldown() {
		if (y <= 0.0f) {
			y = 0.0f;
			fallspeed = 0.0f;
			return;
		}
		fallspeed += 0.02f;
		y -= fallspeed;
		if (y < 0.0f) {
			y = 0.0f;
			fallspeed = 0.0f;
		}
	}

	void draw(const std::vector<ModelWrapper>& modelPool) {
		falldown();
		if (modelIndex >= modelPool.size()) return;

		glPushMatrix();
		glTranslatef(x, y, z);
		glRotatef(angle, 0.0f, 1.0f, 0.0f);
		modelPool[modelIndex].draw3D();
		glPopMatrix();
	}
};
std::vector<Object3D> modelObjectList;

struct SpawnModel {
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float yaw = 0.0f;
};

SpawnModel getPlacementTransform(const Camera& baseCam, float distance, float angle) {
	Camera tmp = baseCam;
	tmp.speed = distance;
	tmp.Forward();

	return SpawnModel{
		static_cast<float>(tmp.x),
		static_cast<float>(tmp.y),
		static_cast<float>(tmp.z),
		static_cast<float>(tmp.yaw + angle)
	};
}

std::ifstream& getModelsFile()
{
	static std::ifstream modelsFile;
	static std::string currentFileName;

	if (!modelsFile.is_open() || currentFileName != models_fileName) {
		modelsFile.close();
		modelsFile.clear();
		modelsFile.open(models_fileLocation + models_fileName);
		currentFileName = models_fileName;
	}
	else {
		modelsFile.clear();
		modelsFile.seekg(0);
	}

	if (!modelsFile.is_open()) {
		std::cerr << "ERROR: " << models_fileName << " file is not found!" << '\n';
		exit(1);
	}

	return modelsFile;
}

static std::string getTexture(
	const std::string& fileLocation,
	const std::string fileName,
	bool forceReload = false)
{
	static std::string currentFile;
	const std::filesystem::path fullPath = std::filesystem::path(fileLocation) / fileName;
	const std::string fullPathStr = fullPath.string();

	if (texturesLoaded && !forceReload && currentFile == fullPathStr) {
		return fullPathStr;
	}

	if (!std::filesystem::exists(fullPath)) {
		std::cerr << "Warning: texture not found: " << fullPathStr << '\n';
		texturesLoaded = false;
		return {};
	}

	currentFile = fullPathStr;
	return fullPathStr;
}

enum class TextureEnvMode {
	Replace,
	Modulate
};

struct RenderConfig {
	TextureEnvMode textureMode = TextureEnvMode::Modulate;
	bool textureEnable = true;
	float dirLight[3] = { 0.0f, 0.0f, 1.0f };
	float dirLight2[3] = { 0.0f, 0.0f, -1.0f };
	float pointLightSize = 0.05f;
};
inline RenderConfig renderCfg{};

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

// vectoral 3D text (3D) at the origin
void text3D(const char* string, ...)
{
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

static void drawGround()
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);

	groundTexture.use();
	Texture::modulate();

	glColor3f(0.5f, 0.5f, 0.5f);
	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-50.0f, 0.0f, 50.0f);
	glTexCoord2f(32.0f, 0.0f);
	glVertex3f(50.0f, 0.0f, 50.0f);
	glTexCoord2f(32.0f, 32.0f);
	glVertex3f(50.0f, 0.0f, -50.0f);
	glTexCoord2f(0.0f, 32.0f);
	glVertex3f(-50.0f, 0.0f, -50.0f);
	glEnd();

	glPopAttrib();
}

static void drawCrosshair()
{
	float aspect = (winHeight > 0) ? (float)winWidth / (float)winHeight : 1.0f;
	//printf("aspect: %.4f (winWidth: %d, winHeight: %d)\n", aspect, winWidth, winHeight);

	float crosshair_gap = 0.008f;
	float crosshair_size = 0.016f;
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

static void draw2DHud()
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(-winWidth / 2.0, winWidth / 2.0, -winHeight / 2.0, winHeight / 2.0, 0.0, 1000.0);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	// Small Icon of Current 3D Object
	if (!models.empty())
	{
		glPushMatrix();
		glTranslatef(-winWidth / 2.0f + 100.0f, winHeight / 2.0f - 100.0f, -100.0f);
		glRotatef(icon_angle, 0.0f, 1.0f, 0.0f);
		models[current].draw2D();
		glPopMatrix();
	}

	// Info
	glColor3f(0.0f, 0.0f, 0.0f);
	print(-winWidth / 2 + 200, -winHeight / 2 + 30, GLUT_BITMAP_9_BY_15,
		"Tab: Change | MOUSE1: Spawn | MOUSE2: Preview | WASD: Move | R: Rotate");

	glPopMatrix(); // GL_MODELVIEW

	glMatrixMode(GL_PROJECTION);
	glPopMatrix(); // GL_PROJECTION

	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();

}

static void showLoadingScreen(const char* message)
{
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);
	glClearColor(0.15f, 0.15f, 0.18f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-winWidth / 2, winWidth / 2, -winHeight / 2, winHeight / 2, -1, 1);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glColor3f(1.0f, 1.0f, 1.0f);
	int textWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)message);
	print(-textWidth / 2, 0, GLUT_BITMAP_HELVETICA_18, "%s", message);

	glutSwapBuffers();
	glFlush();
}

static bool loadSingleModel(
	const std::string& dir,
	const std::string& file,
	float scale3D,
	float scale2D,
	float tY3D,
	float tY2D,
	int index
)
{
	std::string status = "Loading #" + std::to_string(index) + ": [" + file + "]";
	showLoadingScreen(status.c_str());

	auto model3D = std::make_unique<Model>();
	model3D->Load(dir, file);

	models.emplace_back(
		scale3D,
		scale2D,
		std::move(model3D),
		tY3D,
		tY2D
	);

	return true;
}

static void finishLoading(bool loadSucceeded, bool& loadedFlag, const char* assetName)
{
	loadedFlag = loadSucceeded;

	const std::string msg = loadSucceeded
		? (std::string("All ") + assetName + "s Loaded!")
		: (std::string(assetName) + " Load Failed!");

	(loadSucceeded ? std::cout : std::cerr) << msg << '\n';
	showLoadingScreen(msg.c_str());
}

static void loadModels()
{
	std::string dir, file;
	float scale3D, scale2D, tY3D, tY2D;
	std::string line;
	std::ifstream& modelsFile = getModelsFile();

	std::getline(modelsFile, line); // read the first line, and skip it
	int ind = 1;
	bool loadSucceeded = true;

	while (modelsFile >> dir >> file >> scale3D >> scale2D >> tY3D >> tY2D)
	{
		if (!loadSingleModel(dir, file, scale3D, scale2D, tY3D, tY2D, ind)) {
			loadSucceeded = false;
			break;
		}
		ind++;
	}

	if (!modelsFile.eof()) {
		std::cerr << "Warning: models.cfg parse stopped early (format/read error).\n";
		loadSucceeded = false;
	}

	modelsFile.close();
	finishLoading(loadSucceeded, modelsLoaded, "Model");
}

static void loadTexture(Texture& tempTexture, const std::string fileLocation, const std::string fileName, bool forceReload)
{
	bool loadSucceeded = false;
	showLoadingScreen("Loading texture");

	const std::string fullPath = getTexture(fileLocation, fileName, forceReload);

	if (fullPath.empty()) {
		std::cerr << "Error: texture path is empty.\n";
	}
	else if (!tempTexture.Load(fullPath.c_str())) {
		std::cerr << "Error: failed to load texture: " << fullPath << '\n';
	}
	else {
		loadSucceeded = true;
	}

	finishLoading(loadSucceeded, texturesLoaded, "Texture");
}

static void applyLighting(const RenderConfig& cfg)
{
	glEnable(GL_LIGHTING);

	// Add two directional light sources
	whiteLS1.addDirectionalLS(cfg.dirLight[0], cfg.dirLight[1], cfg.dirLight[2]);
	whiteLS2.addDirectionalLS(cfg.dirLight2[0], cfg.dirLight2[1], cfg.dirLight2[2]);
}

static void applyTextures(const RenderConfig& cfg)
{
	if (!cfg.textureEnable) {
		Texture::off();
		return;
	}

	Texture::on();
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, toGlTextureEnvMode(cfg.textureMode));
}

static void renderModels()
{
	if (modelObjectList.empty()) { return; }

	for (auto& elem : modelObjectList) {
		elem.draw(models);
	}
}

static void setupCamera()
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	const float aspect = static_cast<float>(winWidth) / static_cast<float>(winHeight);
	gluPerspective(FOVY, aspect, NEAR_PLANE, FAR_PLANE);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	cam.LookAt();

}

static void previewModel()
{
	if (!mouseDown || rightClick || models.empty()) {
		return;
	}

	const SpawnModel t = getPlacementTransform(cam, 5.0f, model_angle);
	Object3D preview(0.0f, 0.0f, 0.0f, 0.0f, static_cast<size_t>(current));

	glPushMatrix();
	glTranslatef(t.x, t.y, t.z);
	glRotatef(t.yaw, 0.0f, 1.0f, 0.0f);
	preview.draw(models);
	glPopMatrix();
}

static void displayHud()
{
	draw2DHud();
	drawCrosshair();
}

static void displayScene()
{
	glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	setupCamera();
	applyLighting(renderCfg);
	applyTextures(renderCfg);

	renderModels();
	drawGround();
	previewModel();
	displayHud();

	glutSwapBuffers();
}


void onKeydown(unsigned char key, int x, int y)
{
	if (key == 27) // exit when ESC is pressed.
		exit(0);

	if (key == '\t') {
		if (!models.empty()) {
			current = (current + 1) % static_cast<int>(models.size());
		}
	}

	switch (key)
	{
	case 'w': case 'W': wKey = true; break;
	case 's': case 'S': sKey = true; break;
	case 'a': case 'A': aKey = true; break;
	case 'd': case 'D': dKey = true; break;
	case 'r': case 'R': model_angle = fmodf(model_angle + 90.0f, 360.0f); break;
	}

}

void onKeyup(unsigned char key, int x, int y)
{
	if (key == 27)
		exit(0);

	switch (key)
	{
	case 'w': case 'W': wKey = false; break;
	case 's': case 'S': sKey = false; break;
	case 'a': case 'A': aKey = false; break;
	case 'd': case 'D': dKey = false; break;
	}

}

void onClick(int button, int status, int x, int y)
{
#if MOUSE == 1
	if (button == GLUT_MIDDLE_BUTTON && status == GLUT_DOWN) {
		capture = !capture;
		if (capture)
		{
			glutSetCursor(GLUT_CURSOR_NONE);
			glutWarpPointer(halfWidth, halfHeight);

			mouseX = halfWidth;
			mouseY = halfHeight;
		}
		else {
			glutSetCursor(GLUT_CURSOR_INHERIT);
		}
	}

	if (button == GLUT_RIGHT_BUTTON && status == GLUT_DOWN) {
		rightClick = !rightClick;
	}

	if (button == GLUT_LEFT_BUTTON && status == GLUT_DOWN) {
		if (!models.empty()) {
			SpawnModel t = getPlacementTransform(cam, 5.0f, model_angle);
			modelObjectList.push_back(Object3D(t.x, t.y, t.z, t.yaw, static_cast<size_t>(current)));
		}
		mouseDown = false;
	}
#endif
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

void onMovedownKey(int x, int y)
{
#if MOUSE == 1
	mouseDown = true;
#endif	
}

void onMove(int x, int y)
{

#if MOUSE == 1
	mouseX = x;
	mouseY = y;
#endif

}

#if TIMER_ON == 1
void onTimer(int v)
{
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);

	icon_angle++;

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

static void Init()
{
	if (winWidth <= 0) winWidth = WINDOW_WIDTH;
	if (winHeight <= 0) winHeight = WINDOW_HEIGHT;
	halfWidth = winWidth >> 1;
	halfHeight = winHeight >> 1;

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);

	whiteLS1.init();
	whiteLS2.init();

	glEnable(GL_NORMALIZE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	///////////// loading /////////////
	std::string loadingStatus = "Loading...";
	showLoadingScreen(loadingStatus.c_str());
	glutMainLoopEvent();
	loadModels();
	loadTexture(groundTexture, groundTexture_fileLocation, groundTexture_fileName, false);

	glutSetCursor(GLUT_CURSOR_NONE);
	glutWarpPointer(halfWidth, halfHeight);
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("13_editor3D");

	glutDisplayFunc(displayScene);
	glutReshapeFunc(onResize);

	Init();

	// keyboard registration
	glutKeyboardFunc(onKeydown);
	//glutSpecialFunc(onSpecialKeydown);

	glutKeyboardUpFunc(onKeyup);
	//glutSpecialUpFunc(onSpecialKeyup);

	// mouse registration
	glutMouseFunc(onClick);
	glutMotionFunc(onMovedownKey);
	//glutMotionFunc(onMoveupKey);
	glutPassiveMotionFunc(onMove);

#if  TIMER_ON == 1
	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
#endif

	glutMainLoop();

	return 0;
}