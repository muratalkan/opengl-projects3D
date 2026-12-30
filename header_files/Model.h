#pragma once

#include "OBJ_Loader.h" 
#include <GL/freeglut.h>
#include "texture.h"
#include <map>

using namespace std;

class Model {
public:
	objl::Loader meshes; // collection of triangles
	map<string, Texture *> textureList;
	GLuint displayListID;
	objl::Vector3 minBox, maxBox; // bounding box
	int width, height, depth;
	int scale;

	void Load(string path, string filename) {
		string fullpath = path + "/" + filename;
		int start = glutGet(GLUT_ELAPSED_TIME);
		
		
		if (!meshes.LoadFile(fullpath)) {
			cout << "Error: Loading " << fullpath << endl;
			exit(1);
		}
		int diff = glutGet(GLUT_ELAPSED_TIME) - start;
		cout << "Loaded in " << diff << " ms" << endl;

		cout << "Loaded 3D Model : " << fullpath << endl;
		loadTextures(path);

		// Create Display List for the model
		displayListID = glGenLists(1);
		glNewList(displayListID, GL_COMPILE);
		renderAll();
		width = maxBox.X - minBox.X;
		height = maxBox.Y - minBox.Y;
		depth = maxBox.Z - minBox.Z;
		scale = max(width, max(height, depth));
		glEndList();
	}

	int max(int a, int b) {
		return a > b ? a : b;
	}

	void render() {
		glCallList(displayListID);
	}

	void applyMaterial(objl::Mesh &curMesh) {
		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, (GLfloat *)&curMesh.MeshMaterial.Ka);
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, (GLfloat *)&curMesh.MeshMaterial.Kd);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, (GLfloat *)&curMesh.MeshMaterial.Ks);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, curMesh.MeshMaterial.Ns);
	}
	void renderAll() {
		for (int i = 0; i < meshes.LoadedMeshes.size(); i++) {
			objl::Mesh curMesh = meshes.LoadedMeshes[i];

			applyMaterial(curMesh);
			glPushAttrib(GL_ENABLE_BIT);
			// search texture to apply
			if (textureList.find(curMesh.MeshMaterial.map_Kd) == textureList.end()) {
				Texture::off();
				glColor3fv((GLfloat *)&curMesh.MeshMaterial.Kd);
			}
			else {
				textureList[curMesh.MeshMaterial.map_Kd]->use();
			}

			// draw triangles
			glBegin(GL_TRIANGLES);
			for (int j = 0; j < curMesh.Indices.size(); j++) {
				int V = curMesh.Indices[j];
				glTexCoord2f(curMesh.Vertices[V].TextureCoordinate.X, curMesh.Vertices[V].TextureCoordinate.Y);
				glNormal3f(curMesh.Vertices[V].Normal.X, curMesh.Vertices[V].Normal.Y, curMesh.Vertices[V].Normal.Z);
				glVertex3f(curMesh.Vertices[V].Position.X, curMesh.Vertices[V].Position.Y, curMesh.Vertices[V].Position.Z);
			
				if (curMesh.Vertices[V].Position.X < minBox.X) minBox.X = curMesh.Vertices[V].Position.X;
				if (curMesh.Vertices[V].Position.Y < minBox.Y) minBox.Y = curMesh.Vertices[V].Position.Y;
				if (curMesh.Vertices[V].Position.Z < minBox.Z) minBox.Z = curMesh.Vertices[V].Position.Z;

				if (curMesh.Vertices[V].Position.X > maxBox.X) maxBox.X = curMesh.Vertices[V].Position.X;
				if (curMesh.Vertices[V].Position.Y > maxBox.Y) maxBox.Y = curMesh.Vertices[V].Position.Y;
				if (curMesh.Vertices[V].Position.Z > maxBox.Z) maxBox.Z = curMesh.Vertices[V].Position.Z;
			}
			glEnd();
			glPopAttrib();
		}
	}

	void loadTextures(string path) {
		for (int i = 0; i < meshes.LoadedMeshes.size(); i++) {
			objl::Mesh curMesh = meshes.LoadedMeshes[i];
			string textureName = curMesh.MeshMaterial.map_Kd; // diffuse texture mapping

			if (!textureName.empty() && textureList.find(textureName) == textureList.end()) {
				Texture *t = new Texture();
				string fullpath = path + "/" + textureName;
				int res = t->Load(fullpath.c_str()); // string -> const char *
				if (!res) {
					cout << "Error : Texture File " << fullpath << endl;
				}
				else {
					textureList.insert(make_pair(curMesh.MeshMaterial.map_Kd, t)); // insert <string, Texture*> into map
					cout << "Loaded Texture:" << fullpath << endl;
				}
			}
		}
	}
};
