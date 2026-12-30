#pragma once
#include <math.h>
#include <GL/freeglut.h>

#define D2R 0.0174532925

class Camera2D {
public:
	float x, y, angle, zoom;

	Camera2D(float px, float py, float pAngle = 0, float pZoom = 1.0) {
		this->x = px;
		this->y = py;
		this->angle = pAngle;
		this->zoom = pZoom;
	}

	void turn(float angle) {
		this->angle += angle;
	}

	void zooming(float zoom) {
		this->zoom += zoom;
		if (this->zoom > 5) this->zoom = 5;
		if (this->zoom < 0.1) this->zoom = 0.1;
	}

	void forward(float speed) {
		this->x += speed * cos((this->angle + 90.0) * D2R); // -sin(angle*D2R)
		this->y += speed * sin((this->angle + 90.0) * D2R); //  cos(angle*D2R)
	}

	// View Transformation acting on all the objects in the scene.
	// Inverse transform of camera Transformation:
	// INV(Tr(x,y)*R(angle)*S(zoom, zoom)) --> S(1/zoom, 1/zoom)*R(-angle)*Tr(-x,-y)
	void lookAt() {
		glScalef(1.0 / this->zoom, 1.0 / this->zoom, 1); 
		glRotatef(-this->angle, 0, 0, 1);
		glTranslatef(-this->x, -this->y, 0);
	}
};