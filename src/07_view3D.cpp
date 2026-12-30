#include <GL/freeglut.h>
#include <stdio.h>

#define WINDOW_WIDTH  1024
#define WINDOW_HEIGHT 768

int object_angle = 0 ;


void drawBasicCube(int type) 
{
	glBegin(type); // Front
		glVertex3f(-1,1,1) ;
		glVertex3f(-1,-1,1) ;
		glVertex3f( 1,-1,1) ;
		glVertex3f( 1,1,1) ;
	glEnd();

	glBegin(type); // Back
		glVertex3f(-1,1,-1) ;
		glVertex3f(-1,-1,-1) ;
		glVertex3f( 1,-1,-1) ;
		glVertex3f( 1,1,-1) ;
	glEnd();

	glBegin(type); // Right
		glVertex3f(1,1,1) ;
		glVertex3f(1,1,-1) ;
		glVertex3f( 1,-1,-1) ;
		glVertex3f( 1,-1,1) ;
	glEnd();
	
	glBegin(type); // Left
		glVertex3f(-1,1,1) ;
		glVertex3f(-1,1,-1) ;
		glVertex3f( -1,-1,-1) ;
		glVertex3f( -1,-1,1) ;
	glEnd();
	
	glBegin(type); // Top
		glVertex3f(-1, 1, -1);
		glVertex3f( 1, 1, -1);
		glVertex3f( 1, 1,  1);
		glVertex3f(-1, 1, 1);
	glEnd();

	glBegin(type); // Bottom
		glVertex3f(-1, -1, -1);
		glVertex3f(1, -1, -1);
		glVertex3f(1, -1, 1);
		glVertex3f(-1, -1, 1);
	glEnd();
}

void createCubes() 
{
	glColor3f(1.0, 1.0, 0.0);
	drawBasicCube(GL_QUADS);  // solid mode

	glColor3f(0.0, 0.0, 1.0);
	drawBasicCube(GL_LINE_LOOP);  // wireframe mode
}

void display()
{
	glClearColor(0,0,0,0);
	glClear( GL_COLOR_BUFFER_BIT );

	glLoadIdentity();
	glTranslatef(-1, -1, -5);
	glRotatef(-object_angle, 1, 1, 1);
	createCubes();

	glLoadIdentity();
	glTranslatef(4, 1, -10);
	glRotatef(object_angle, 1, 1, 1);
	glScalef(3, 1, 1);
	createCubes();

	glutSwapBuffers();
}


void onKeyDown(unsigned char key, int x, int y )
{
   if ( key == 27 )
	   exit(0);

   glutPostRedisplay(); // to refresh the window it calls display() function
}

void onResize( int w, int h )
{
	glViewport( 0,0,w,h) ;
	glMatrixMode( GL_PROJECTION );
	glLoadIdentity();
	
	// Perspective Camera
	gluPerspective( 70, w *1.0 / h, 1, 1000 ) ;

	glMatrixMode( GL_MODELVIEW);
	glLoadIdentity();
}

void onGameLoop( int v ) 
{
	glutTimerFunc( 16, onGameLoop, 0 ) ;

	object_angle = object_angle + 1;
		
	// to refresh the window it calls display() function
	glutPostRedisplay() ; // display()
}

void main( int argc, char *argv[] )
{
	glutInit(&argc, argv );
	glutInitDisplayMode( GLUT_RGB | GLUT_DOUBLE | GLUT_MULTISAMPLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow( "07_view3D" ) ;

	glutDisplayFunc( display ) ;
    glutReshapeFunc( onResize );
	
	// keyboard registration
	glutKeyboardFunc( onKeyDown ) ;
	    
	// timer event
	glutTimerFunc( 16, onGameLoop, 0 ) ;

	glutMainLoop();
}