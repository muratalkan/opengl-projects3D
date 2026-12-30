#pragma once

#define D2R 0.01745329

class Excavator {
public:
	float angleFront, angleRear;
	float angleArm, angleBucket;
	float x, y;

	Excavator(float front, float rear, float arm, float bucket, float px, float py) {
		angleFront = front;
		angleRear = rear;
		angleArm = arm;
		angleBucket = bucket;
		x = px;
		y = py;
	}
	// Parts of excavator (body, rims, loader arm, bucket )
	void body() {
		glColor3f(1, 1, 0);
		glBegin(GL_QUADS);
		// lower part
		glVertex2f(-100, 0);
		glVertex2f(-85, -55);
		glVertex2f(100, -40);
		glVertex2f(0, 25);

		// upper part
		glVertex2f(0, 25);
		glVertex2f(100, -40);
		glVertex2f(100, 80);
		glVertex2f(0, 80);
		glEnd();
	}

	void circle(float x, float y, float r) {
		glBegin(GL_POLYGON);
		for (int i = 0; i < 360; i += 10) {
			glVertex2f(x + r * cos(i * D2R), y + r * sin(i * D2R));
		}
		glEnd();
	}

	void wheel() {
		glColor3f(0.1, 0.1, 0.1);
		circle(0, 0, 30);
		glColor3f(1, 1, 0);// yellow
		circle(0, 0, 20);
		glColor3f(0.1, 0.1, 0.1);
		glBegin(GL_LINES);
		glVertex2f(0, 20);
		glVertex2f(0, -20);
		glVertex2f(20, 0);
		glVertex2f(-20, 0);
		glEnd();

	}

	void arm() {
		glColor3f(0, 0, 0);
		glRectf(-150, -10, 15, 10);
		glColor3f(1, 1, 0);
		glRectf(-149, -9, 14, 9);
		glColor3f(0, 0, 0);
		circle(0, 0, 5);

	}

	void bucket() {
		glColor3f(0.5, 0.5, 0.2);
		glBegin(GL_TRIANGLES);
		glVertex2f(-50, -10);
		glVertex2f(10, -10);
		glVertex2f(10, 50);
		glEnd();

		// pivot point
		glColor3f(0, 0, 0);
		circle(0, 0, 5);

		// outline of the bucket
		glBegin(GL_LINE_LOOP);
		glVertex2f(-50, -10);
		glVertex2f(10, -10);
		glVertex2f(10, 50);
		glEnd();
	}

	void draw() {
		glPushMatrix();
		glTranslatef(x, y, 0); // T1
		body();
		// front-wheel
		glPushMatrix();
		// T2
		glTranslatef(-50, -50, 0);
		glRotatef(angleFront, 0, 0, 1);

		wheel();
		glPopMatrix();

		// rear-wheel
		glPushMatrix();
		// T3
		glTranslatef(50, -38, 0);
		glScalef(1.4, 1.4, 1);
		glRotatef(angleRear, 0, 0, 1);

		wheel();
		glPopMatrix();

		// arm
		// T4
		glTranslatef(-60, 0, 0);
		glRotatef(angleArm, 0, 0, 1);
		arm();

		// T5
		glTranslatef(-150, 0, 0);
		glRotatef(angleBucket, 0, 0, 1);
		bucket();
		
		glPopMatrix();
	}

	void move(float a) {
		x += a;
	}

	void rotateArm(float a) {
		angleArm += a;
		if (angleArm > 20 || angleArm < -60) angleArm -= a;
	}

	void rotateBucket(float x) {
		angleBucket += x;
		if (angleBucket < 0 || angleBucket > 90) angleBucket -= x;
	}

	void rotateWheels(float x) {
		angleFront += 1.9 * x;
		angleRear += 1.36 * x;
	}
};