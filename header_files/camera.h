#pragma once

#include <stdio.h>
#include <math.h>
#include <GL/freeglut.h>

#define D2R 0.01745329251

class Camera
{
public:
  double  x, y, z ;
  double  yaw ;   // angle between x and z 
  double  pitch  ;   // angle between y and z
  double  speed ;
  double  dirX ;//direction of camera
  double  dirZ ;//direction of camera
  double  dirY ;

	Camera( double X, double Y, double Z, double Yaw, double Pitch, double Speed )
	{
		x = X; y = Y; z = Z;
		yaw = Yaw;
		pitch = Pitch;
		speed = Speed;
		Update();
	}

	inline void Forward()
	{
		x += speed * dirX ;
		z += speed * dirZ ;
        y += speed * dirY ;
	}

	inline void Backward()
	{
		x -= speed * dirX   ;
		z -= speed * dirZ   ;
		y -= speed * dirY ;
	}

  inline void TurnRightLeft( double angle )
	{
		yaw = fmod(yaw + angle, 360);
		yaw = yaw < 0 ? yaw + 360 : yaw;
        Update() ;
	}
   
  inline void TurnUpDown(double angle)
  {
	  pitch = fmod(pitch + angle, 360);  
	  
	  if (pitch >= 90) pitch = 89;
	  if (pitch <= -90) pitch = -89;

	  Update();
  }
  inline void Update()
	{
		dirX = -sin(yaw * D2R) * cos(pitch * D2R) ;
		dirY =  sin(pitch * D2R);
		dirZ =  -cos(yaw * D2R) * cos(pitch * D2R) ; 
	}
	inline void LookAt()
	{
		gluLookAt( x, y, z,
			       x+dirX , y+dirY, z+dirZ ,
				   0, 1, 0 );
	}
	inline void Left()
	{
	   x += speed * dirZ   ;
	   z -= speed * dirX ;
  }

	inline void Right()
	{
	   x -= speed * dirZ   ;
	   z += speed * dirX ;
    }
	
	inline void Upward() {
		y += speed ;
	}
	
	inline void Downward() {
	    y -= speed ;
	}
} ;