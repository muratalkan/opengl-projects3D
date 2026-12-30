#pragma once
#include <GL/freeglut.h>
struct Material {
	float ambient_color[4];  // color of pixel that does not see light sources (color of dark areas)
	float dif_color[4]; // color of the object indepent from where you look at it.
	float spec_color[4];
	float shininess; // flatness/roughness of the object, 0 - 128 (metalic shiny surface)
	void use() {
		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient_color);
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, dif_color);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec_color);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess); // 0 (opaque) - 128 (metalic)
	}
};

// You can find Material Parameters from internet.
Material WhiteGlossy = {
	{ 0.1f, 0.1f, 0.1f, 1.0f},
	{ 0.9f, 0.9f, 0.9f, 1.0f},
	{ 1.0f, 1.0f, 1.0f, 1.0f},
	128
};

Material WhiteOpaque = {
	{ 0.5f, 0.5f, 0.5f, 1.0f},
	{ 0.9f, 0.9f, 0.9f, 1.0f},
	{ 0.2f, 0.2f, 0.2f, 0.2f},
	10
};

Material Bronze = {
	{ 0.2125f, 0.1275f, 0.054f, 1.0f },
	{ 0.714f, 0.4284f, 0.18144f, 1.0f },
	{ 0.393548f, 0.271906f, 0.166721f, 1.0f },
	25.6f
};

Material PolishedBronze = {
	{0.25f, 0.148f, 0.06475f, 1.0f  },
	{0.4f, 0.2368f, 0.1036f, 1.0f },
	{0.774597f, 0.458561f, 0.200621f, 1.0f },
	76.8f
};

Material Gold = {
	{ 0.24725f, 0.1995f, 0.0745f, 1.0f },
	{0.75164f, 0.60648f, 0.22648f, 1.0f },
	{0.628281f, 0.555802f, 0.366065f, 1.0f },
	51.2f
};

Material PolishedGold = {
	{ 0.24725f, 0.2245f, 0.0645f, 1.0f },
	{0.34615f, 0.3143f, 0.0903f, 1.0f },
	{ 0.797357f, 0.723991f, 0.208006f, 1.0f},
	83.2f
};


Material Pearl = {
	{ 0.25f, 0.20725f, 0.20725f, 0.922f },
	{1.0f, 0.829f, 0.829f, 0.922f },
	{0.296648f, 0.296648f, 0.296648f, 0.922f },
	11.264f
};

Material GreenRubber = {
	{ 0.0f,0.05f,0.0f,1.0f },
	{ 0.4f,0.5f,0.4f,1.0f},
	{0.04f,0.7f,0.04f,1.0f },
	10.0f
};

Material PolishedSilver = {
	{ 0.23125f, 0.23125f, 0.23125f, 1.0f },
	{0.2775f, 0.2775f, 0.2775f, 1.0f },
	{0.773911f, 0.773911f, 0.773911f, 1.0f },
	89.6f
};

Material Copper = {
	{ 0.19125f, 0.0735f, 0.0225f, 1.0f },
	{0.7038f, 0.27048f, 0.0828f, 1.0f },
	{0.256777f, 0.137622f, 0.086014f, 1.0f },
	12.8f
};

Material PolishedCopper = {
	{ 0.2295f, 0.08825f, 0.0275f, 1.0f },
	{0.5508f, 0.2118f, 0.066f, 1.0f },
	{0.580594f, 0.223257f, 0.0695701f, 1.0f },
	51.2f
};

Material WhitePlastic = {
	  { 0.0f,0.0f,0.0f,1.0f },
	  { 0.55f,0.55f,0.55f,1.0f},
	  {0.70f,0.70f,0.70f,1.0f },
	  32.0f
};

Material Chrome = {
	 {0.25f, 0.25f, 0.25f, 1.0f  },
	 {0.4f, 0.4f, 0.4f, 1.0f },
	 {0.774597f, 0.774597f, 0.774597f, 1.0f },
	 76.8f
};

Material Brass = {
	 { 0.329412f, 0.223529f, 0.027451f,1.0f },
	 { 0.780392f, 0.568627f, 0.113725f, 1.0f },
	 { 0.992157f, 0.941176f, 0.807843f, 1.0f },
	 27.8974f
};