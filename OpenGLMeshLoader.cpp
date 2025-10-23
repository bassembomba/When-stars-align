#include "TextureBuilder.h"
#include "Model_3DS.h"
#include "GLTexture.h"
#include <glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <glut.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <cmath>
#include <cstring>
#include <iostream>
#include <corecrt_math.h>
#include <random>
#include <string>
#include <Windows.h>
#include <mmsystem.h>
#include <chrono>
#include <thread>

#ifndef PI
#define PI 3.14159265358979323846
#endif



#define GLUT_KEY_ESCAPE 27
#define DEG2RAD(a) (a * 0.0174532925)

int WIDTH = 1280;
int HEIGHT = 720;
float astronautx = 2.0;
float astronautz = -1.5;
float rotation = 0.0;
float alienrotation = 0.0;

float ufoangle = 0.0;
float droptowerangle = 0.0;
float ufomovement = 0.0;
float ufomovement2 = 5.0;
float spaceshipmovement = 0.0;
int gametime = 300;
bool gameover = false;
bool moveufo = false;
bool drawlvl2astro2 = true;


bool animate = true;
bool goalcollected = false;
bool level2 = false;
bool playedlvl2music = false;
bool enginecollected = false;

bool drawlvl2astro = false;

bool firstperson = false;
bool thirdperson = true;

bool lvl2complete = false;
bool lvl2win= false;
bool won = false;
bool wonmusic = false;


float angle = 0.0f;
float intensityFactor = 0.0;
float lightvar = 0.0;
int health = 4;
int score = 0;

GLuint tex;
char title[] = "3D Model Loader Sample";

// 3D Projection Options
GLdouble fovy = 45.0;
GLdouble aspectRatio = (GLdouble)WIDTH / (GLdouble)HEIGHT;
GLdouble zNear = 0.1;
GLdouble zFar = 100;

int fuelcount = 0;

struct Gascan {
	float x;
	float z;
	bool collected = false;
};
struct Oxygentank {
	float x;
	float z;
	bool collected = false;
};
struct Obstacle {
	float x;
	float z;
	bool hit = false;
};
struct Tire {
	float x;
	float z;
	bool collected = false;
};
struct Wreckage {
	float x;
	float z;
	bool hit = false;
};

Gascan gascans[4];
Oxygentank oxygentanks[4];	
Obstacle obstacles[4];
Tire tires[2];
Wreckage wreckage[4];

class Vector
{
public:
	GLdouble x, y, z;
	Vector() {}
	Vector(GLdouble _x, GLdouble _y, GLdouble _z) : x(_x), y(_y), z(_z) {}
	//================================================================================================//
	// Operator Overloading; In C++ you can override the behavior of operators for you class objects. //
	// Here we are overloading the += operator to add a given value to all vector coordinates.        //
	//================================================================================================//
	void operator +=(float value)
	{
		x += value;
		y += value;
		z += value;
	}
};

Vector Eye(20, 5, 20);
Vector At(0, 0, 0);
Vector Up(0, 1, 0);

int cameraZoom = 0;

// Model Variables
Model_3DS model_house;
Model_3DS model_tree;
Model_3DS astronaut;
Model_3DS spaceship;
Model_3DS alien;
Model_3DS ufo;
Model_3DS gascan;
Model_3DS rubble;
Model_3DS shuttle;
Model_3DS engine;
Model_3DS oxygen;
Model_3DS atat;
Model_3DS tire;
Model_3DS wreck1;
Model_3DS monster;

// Textures
GLTexture tex_ground;

class Vector3f {
public:
	float x, y, z;

	Vector3f(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f) {
		x = _x;
		y = _y;
		z = _z;
	}

	Vector3f operator+(Vector3f& v) {
		return Vector3f(x + v.x, y + v.y, z + v.z);
	}

	Vector3f operator-(Vector3f& v) {
		return Vector3f(x - v.x, y - v.y, z - v.z);
	}

	Vector3f operator*(float n) {
		return Vector3f(x * n, y * n, z * n);
	}

	Vector3f operator/(float n) {
		return Vector3f(x / n, y / n, z / n);
	}

	Vector3f unit() {
		return *this / sqrt(x * x + y * y + z * z);
	}

	Vector3f cross(Vector3f v) {
		return Vector3f(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
	}
};


class Camera {
public:
	Vector3f eye, center, up, originaleye;

	Camera(float eyeX = 4.0f, float eyeY = 1.8f, float eyeZ = -1.5f, float centerX = 0.0f, float centerY = 0.8f, float centerZ = -1.5f, float upX = 0.0f, float upY = 1.0f, float upZ = 0.0f) {
		eye = Vector3f(eyeX, eyeY, eyeZ);
		center = Vector3f(centerX, centerY, centerZ);
		up = Vector3f(upX, upY, upZ);
	}

	void moveX(float d) {
		Vector3f right = up.cross(center - eye).unit();
		eye = eye + right * d;
		center = center + right * d;
	}

	void moveY(float d) {
		eye = eye + up.unit() * d;
		center = center + up.unit() * d;
	}

	void moveZ(float d) {
		Vector3f view = (center - eye).unit();
		eye = eye + view * d;
		center = center + view * d;
	}

	void rotateX(float a) {
		Vector3f view = (center - eye).unit();
		Vector3f right = up.cross(view).unit();
		view = view * cos(DEG2RAD(a)) + up * sin(DEG2RAD(a));
		up = view.cross(right).unit();  // Ensure up is normalized
		center = eye + view;
	}

	void rotateY(float a) {
		Vector3f view = (center - eye).unit();
		Vector3f right = up.cross(view).unit();
		view = view * cos(DEG2RAD(a)) - right * sin(DEG2RAD(a));
		right = view.cross(up).unit();  // Ensure right is normalized
		center = eye + view;
	}

	Vector3f getCenter() {
		return center;
	}


	void look() {
		gluLookAt(
			eye.x, eye.y, eye.z,
			center.x, center.y, center.z,
			up.x, up.y, up.z
		);
	}
};


Camera camera;

GLuint textureID;
GLuint textureID2;
GLuint textureID3;
GLuint textureID4;
GLuint textureID5;
GLuint textureID6;
GLuint textureID7;
GLuint textureID8;


void renderBitmapString(float x, float y, float z, void* font, const char* string) {
	glRasterPos3f(x, y, z);

	for (const char* c = string; *c != '\0'; ++c) {
		glutBitmapCharacter(font, *c);
	}
}

void loadTexture() {
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	int width, height, channels;
	unsigned char* image = stbi_load("background.jpg", &width, &height, &channels, STBI_rgb);

	if (image) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
		stbi_image_free(image);
	}
	else {
		// Handle error loading image
		fprintf(stderr, "Error loading texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	// Load new texture
	glGenTextures(1, &textureID2);
	glBindTexture(GL_TEXTURE_2D, textureID2);

	unsigned char* newImage = stbi_load("earth.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage);
		stbi_image_free(newImage);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID3);
	glBindTexture(GL_TEXTURE_2D, textureID3);

	unsigned char* newImage2 = stbi_load("planet1.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage2) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage2);
		stbi_image_free(newImage2);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID4);
	glBindTexture(GL_TEXTURE_2D, textureID4);

	unsigned char* newImage3 = stbi_load("planet2.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage3) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage3);
		stbi_image_free(newImage3);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID5);
	glBindTexture(GL_TEXTURE_2D, textureID5);

	unsigned char* newImage4 = stbi_load("tatooine.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage4) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage4);
		stbi_image_free(newImage4);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID6);
	glBindTexture(GL_TEXTURE_2D, textureID6);

	unsigned char* newImage6 = stbi_load("mars.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage6) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage6);
		stbi_image_free(newImage6);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID7);
	glBindTexture(GL_TEXTURE_2D, textureID7);

	unsigned char* newImage7 = stbi_load("hud.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage7) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage7);
		stbi_image_free(newImage7);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	// Load new texture
	glGenTextures(1, &textureID8);
	glBindTexture(GL_TEXTURE_2D, textureID8);

	unsigned char* newImage8 = stbi_load("mars2.jpg", &width, &height, &channels, STBI_rgb);

	if (newImage8) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, newImage8);
		stbi_image_free(newImage8);
	}
	else {
		fprintf(stderr, "Error loading new texture\n");
		exit(EXIT_FAILURE);
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);



}
void drawWall1(double thickness) {
	glPushMatrix();
	glTranslated(0.5, -127.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	if (gametime % 20 == 0) {
		glColor3f(0.2f, 0.0f, 0.3f);
	}
	glTranslated(0.7, -127.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();
}
void drawWall2(double thickness) {
	glPushMatrix();
	glTranslated(0.5, -12.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.7, -12.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();
}
void drawWall3(double thickness) {
	glPushMatrix();
	glTranslated(0.5, -12.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.7, -12.0 * thickness, 1.0);
	glScaled(0.1, thickness, 2.5);
	glutSolidCube(1);
	glPopMatrix();
}
void drawFloor(double thickness) {
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID8);

	glBegin(GL_QUADS);

	// Front face
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-4.0, 0.5 * thickness, -2.4);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(2.7, 0.5 * thickness, -2.4);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(2.7, 0.5 * thickness, 3.5);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(-4.0, 0.5 * thickness, 3.5);
	glEnd();

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();



	//glPushMatrix();
	//glTranslated(-0.9, 0.5 * thickness, 1.0);
	//glScaled(6.5, thickness, 5.5);
	//glutSolidCube(1);
	//glPopMatrix();
}
void drawFloor2(double thickness) {
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID6);

	glBegin(GL_QUADS);

	// Front face
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-9.5, 0.5 * thickness, -9.5);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(9.5, 0.5 * thickness, -9.5);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(9.5, 0.5 * thickness, 9.5);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(-9.5, 0.5 * thickness, 9.5);
	glEnd();

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();


	/*glPushMatrix();
	glTranslated(-0.9, 0.5 * thickness, 1.0);
	glScaled(10.5, thickness, 7.5);
	
	glutSolidCube(1);
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();*/
}

void drawAlien() {
	glPushMatrix();

	
	
	//glTranslatef(0.2, 0.1, 2.0);
	glScaled(1.0, 1.0, 1.0);
	glColor3f(0.0, 0.8, 0.0);
	alien.Draw();








	glPopMatrix();

	



	
}
void drawLonelyAstronaut() {
	glPushMatrix();

	glTranslatef(2.1, 0.45, 0.2);

	// Apply rotation
	glRotatef(-droptowerangle, 0.0f, 1.0f, 0.0f);

	// Translate back to the original position
	glTranslatef(-2.1, -0.45, -0.2);


	// Astronaut body
	glColor3f(1.0, 1.0, 1.0); // White color
	glPushMatrix();
	glTranslatef(2.1, 0.25, 0.2);
	glScaled(0.10, 0.2, 0.15);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut helmet
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor4f(0.53, 0.81, 0.98, 0.5); // Light blue color with transparency
	glPushMatrix();
	glTranslatef(2.1, 0.45, 0.2);
	glutSolidSphere(0.1, 50, 50); // Helmet sphere
	glPopMatrix();

	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	// Astronaut head
	glColor3f(0.8, 0.6, 0.58); // Light blue color
	glPushMatrix();
	glTranslatef(2.1, 0.45, 0.2);
	glutSolidSphere(0.05, 50, 50); // Head sphere
	glPopMatrix();

	// Astronaut eye 1
	glColor3f(1.0, 1.0, 1.0); // Light blue color
	glPushMatrix();
	glTranslatef(2.07, 0.45, 0.183);
	glutSolidSphere(0.019, 50, 50); // Head sphere
	glPopMatrix();

	// Astronaut pupil 1
	glColor3f(0.0, 0.0, 0.0); // Light blue color
	glPushMatrix();
	glTranslatef(2.065, 0.45, 0.183);
	glutSolidSphere(0.0155, 50, 50); // Head sphere
	glPopMatrix();

	// Astronaut eye 2
	glColor3f(1.0, 1.0, 1.0); // Light blue color
	glPushMatrix();
	glTranslatef(2.07, 0.45, 0.223);
	glutSolidSphere(0.019, 50, 50); // Head sphere
	glPopMatrix();

	// Astronaut pupil 2
	glColor3f(0.0, 0.0, 0.0); // Light blue color
	glPushMatrix();
	glTranslatef(2.065, 0.45, 0.223);
	glutSolidSphere(0.0155, 50, 50); // Head sphere
	glPopMatrix();



	// Astronaut boot 1
	glColor3f(1.0, 0.55, 0.0); // Orange color
	glPushMatrix();
	glTranslatef(2.1, 0.05, 0.255);
	glScaled(0.12, 0.07, 0.08);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut boot 2
	glColor3f(1.0, 0.55, 0.0); // Orange color
	glPushMatrix();
	glTranslatef(2.1, 0.05, 0.14);
	glScaled(0.12, 0.07, 0.08);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut leg 1
	glColor3f(1.0, 1.0, 1.0); // white
	glPushMatrix();
	glTranslatef(2.1, 0.12, 0.25);
	glScaled(0.05, 0.1, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut leg 2
	glColor3f(1.0, 1.0, 1.0); // white
	glPushMatrix();
	glTranslatef(2.1, 0.12, 0.147);
	glScaled(0.05, 0.1, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut arm 1
	glColor3f(1.0, 1.0, 1.0); // white
	glPushMatrix();
	glTranslatef(2.1, 0.275, 0.28);
	glRotatef(-55, 1, 0, 0);
	glScaled(0.05, 0.18, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	// Astronaut arm 2
	glColor3f(1.0, 1.0, 1.0); // white
	glPushMatrix();
	glTranslatef(2.1, 0.275, 0.12);
	glRotatef(55, 1, 0, 0);
	glScaled(0.05, 0.18, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	glPopMatrix();


}
void drawAstronaut() {
	glPushMatrix();

	// Apply rotation
	glRotatef(rotation, 0.0f, 1.0f, 0.0f);
	glColor3f(1.0, 1.0, 1.0); // white
	glScaled(0.4,0.4,0.4);
	astronaut.Draw();
	glPopMatrix();


}
float astronaut2x = -8.4;
float astronaut2z = 0.0;

void drawAstronaut2() {
	if (drawlvl2astro2 == true) {
		glPushMatrix();
		// Apply rotation
		glRotatef(rotation, 0.0f, 1.0f, 0.0f);
		glColor3f(0.5, 0.5, 0.5); // white
		glScaled(0.5, 0.5, 0.5);
		astronaut.Draw();
		glPopMatrix();
	}


}

void drawCone(double base, double height, int slices, int stacks) {
	glPushMatrix();
	glRotated(-90.0, 1.0, 0.0, 0.0);
	gluCylinder(gluNewQuadric(), base, 0.0, height, slices, stacks);
	glPopMatrix();
}




//=======================================================================
// Lighting Configuration Function
//=======================================================================
void InitLightSource()
{
	// Enable Lighting for this OpenGL Program
	glEnable(GL_LIGHTING);

	// Enable Light Source number 0
	// OpengL has 8 light sources
	glEnable(GL_LIGHT0);

	// Define Light source 0 ambient light
	GLfloat ambient[] = { 0.1f, 0.1f, 0.1, 1.0f };
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);

	// Define Light source 0 diffuse light
	GLfloat diffuse[] = { 0.5f, 0.5f, 0.5f, 1.0f };
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

	// Define Light source 0 Specular light
	GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

	// Finally, define light source 0 position in World Space
	GLfloat light_position[] = { 0.0f, 10.0f, 0.0f, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);
}

//=======================================================================
// Material Configuration Function
//======================================================================
void InitMaterial()
{
	// Enable Material Tracking
	glEnable(GL_COLOR_MATERIAL);

	// Sich will be assigneet Material Properties whd by glColor
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

	// Set Material's Specular Color
	// Will be applied to all objects
	GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_SPECULAR, specular);

	// Set Material's Shine value (0->128)
	GLfloat shininess[] = { 96.0f };
	glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}

//=======================================================================
// OpengGL Configuration Function
//=======================================================================
void myInit(void)
{
	glClearColor(0.0, 0.0, 0.0, 0.0);

	glMatrixMode(GL_PROJECTION);

	glLoadIdentity();

	gluPerspective(fovy, aspectRatio, zNear, zFar);
	//*******************************************************************************************//
	// fovy:			Angle between the bottom and top of the projectors, in degrees.			 //
	// aspectRatio:		Ratio of width to height of the clipping plane.							 //
	// zNear and zFar:	Specify the front and back clipping planes distances from camera.		 //
	//*******************************************************************************************//

	glMatrixMode(GL_MODELVIEW);

	glLoadIdentity();

	gluLookAt(Eye.x, Eye.y, Eye.z, At.x, At.y, At.z, Up.x, Up.y, Up.z);
	//*******************************************************************************************//
	// EYE (ex, ey, ez): defines the location of the camera.									 //
	// AT (ax, ay, az):	 denotes the direction where the camera is aiming at.					 //
	// UP (ux, uy, uz):  denotes the upward orientation of the camera.							 //
	//*******************************************************************************************//

	InitLightSource();

	InitMaterial();

	glEnable(GL_DEPTH_TEST);

	glEnable(GL_NORMALIZE);
}

//=======================================================================
// Render Ground Function
//=======================================================================
void RenderGround()
{
	glDisable(GL_LIGHTING);	// Disable lighting 

	glColor3f(0.6, 0.6, 0.6);	// Dim the ground texture a bit

	glEnable(GL_TEXTURE_2D);	// Enable 2D texturing

	glBindTexture(GL_TEXTURE_2D, tex_ground.texture[0]);	// Bind the ground texture

	glPushMatrix();
	glBegin(GL_QUADS);
	glNormal3f(0, 1, 0);	// Set quad normal direction.
	glTexCoord2f(0, 0);		// Set tex coordinates ( Using (0,0) -> (5,5) with texture wrapping set to GL_REPEAT to simulate the ground repeated grass texture).
	glVertex3f(-20, 0, -20);
	glTexCoord2f(5, 0);
	glVertex3f(20, 0, -20);
	glTexCoord2f(5, 5);
	glVertex3f(20, 0, 20);
	glTexCoord2f(0, 5);
	glVertex3f(-20, 0, 20);
	glEnd();
	glPopMatrix();

	glEnable(GL_LIGHTING);	// Enable lighting again for other entites coming throung the pipeline.

	glColor3f(1, 1, 1);	// Set material back to white instead of grey used for the ground texture.
}


void setupLights() {
	// Ambient light
	GLfloat ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);

	// Light 0 - Spotlight
	GLfloat position[] = { 5.0f * cos(angle), 2.0f, -2.0f * sin(angle), 1.0f }; // Fourth component is 1.0 for positional light
	GLfloat direction[] = { -sin(angle), -1.0f, -cos(angle) }; // Spotlight direction

	GLfloat ambient0[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	GLfloat diffuse0[] = { 4.0f, 4.0f, 4.0f, 4.0f };
	GLfloat specular0[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	glLightfv(GL_LIGHT0, GL_POSITION, position);
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, direction);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient0);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse0);
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular0);

	// Spotlight parameters
	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 45.0f); // Spotlight cone angle
	glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 10.0f); // Spotlight exponent
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// 
	// Light 1 - Point light
	GLfloat position1[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Positional light
	GLfloat ambient1[] = { 0.4f, 0.0f, 0.0f, 1.0f }; // Ambient light
	GLfloat diffuse1[] = { intensityFactor, 0.0, 0.0, 1.0f };
	GLfloat specular1[] = { intensityFactor, intensityFactor, intensityFactor, 1.0f }; // Specular light

	glLightfv(GL_LIGHT1, GL_POSITION, position1);
	glLightfv(GL_LIGHT1, GL_AMBIENT, ambient1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse1);
	glLightfv(GL_LIGHT1, GL_SPECULAR, specular1);


	//light 2 (level 2)
	GLfloat ambient2[] = { 0.7f, 0.7f, 0.7f, 1.0f };
	GLfloat diffuse2[] = { 0.7f, 0.5f, 0.5f, 1.0f };
	GLfloat specular2[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat shininess2[] = { 50.0f };

	GLfloat lightPosition2[] = { -7.0f, 6.0f, 3.0f, 0.0f };

	glLightfv(GL_LIGHT2, GL_AMBIENT, ambient2);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, diffuse2);
	glLightfv(GL_LIGHT2, GL_SPECULAR, specular2);
	glLightfv(GL_LIGHT2, GL_POSITION, lightPosition2);



	// Material properties
	GLfloat materialAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat materialDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
	GLfloat materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat materialShininess[] = { 50.0f };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, materialAmbient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, materialDiffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, materialSpecular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, materialShininess);
}


void setupCamera() {
	glEnable(GL_DEPTH_TEST);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60, 640.0 / 480.0, 0.001, 100);


	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glEnable(GL_BLEND);  // Enable blending for transparency
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	camera.look();
}
void drawDropSeat() {
	//seat 1
	glPushMatrix();
	glTranslated(0.0, -0.2, 0.45);
	glScaled(0.05, 0.5, 0.05);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.0, -0.2, 0.2);
	glScaled(0.05, 0.5, 0.05);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.0, -0.45, 0.3);
	glScaled(0.2, 0.05, 0.5);
	glutSolidCube(1);
	glPopMatrix();

	//seat 2

	glPushMatrix();
	glTranslated(0.0, -0.2, 1.75);
	glScaled(0.05, 0.5, 0.05);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.0, -0.2, 1.5);
	glScaled(0.05, 0.5, 0.05);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0.0, -0.45, 1.6);
	glScaled(0.2, 0.05, 0.5);
	glutSolidCube(1);
	glPopMatrix();


}
void drawDropTower() {
	glTranslatef(-3.0, 0.0, 0.0);
	glColor3f(0.25, 0.0, 0.25);
	glPushMatrix();
	glTranslatef(-0.6, 2.0, 1.0);
	glRotatef(droptowerangle, 0.0, 1.0, 0.0);
	glRotatef(90, 1.0, 0.0, 0.0);


	gluCylinder(gluNewQuadric(), 0.1, 0.1, 2.0, 10, 5);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.0, 0.5, 0.0);

	glTranslatef(-0.6, 1.0, 0.0);
	glTranslatef(0.0, 0.0, 1.0);
	glRotatef(droptowerangle, 0.0, 1.0, 0.0);
	glRotatef(45, 0.0, 1.0, 0.0);
	glTranslatef(0.0, 0.0, -1.0);

	drawDropSeat();
	gluCylinder(gluNewQuadric(), 0.05, 0.05, 2.0, 10, 5);
	glPopMatrix();

	glPushMatrix();

	glTranslatef(-0.6, 1.0, 0.0);
	glTranslatef(0.0, 0.0, 1.0);
	glRotatef(droptowerangle, 0.0, 1.0, 0.0);
	glRotatef(-45, 0.0, 1.0, 0.0);
	glTranslatef(0.0, 0.0, -1.0);
	//glRotatef(90, 1.0, 0.0, 0.0);

	drawDropSeat();
	gluCylinder(gluNewQuadric(), 0.05, 0.05, 2.0, 10, 5);
	glPopMatrix();


}

void drawDropSphere(float scale, GLuint textureID) {
	glPushMatrix();
	glRotatef(-droptowerangle, 0.0, 0.0, 1.0);

	// Translate to the position

	glScalef(scale, scale, scale);

	// Enable texture mapping
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID);  // Assuming textureID is the ID of your sphere texture

	// Draw the sphere with texture coordinates
	glBegin(GL_QUAD_STRIP);
	for (int j = 0; j <= 10; j++) {
		for (int i = 0; i <= 10; i++) {
			float u = static_cast<float>(i) / 10;
			float v = static_cast<float>(j) / 10;

			// Use gluSphere to get the vertices of the sphere
			float x = 2.1 * sin(v * PI) * cos(u * 2 * PI);
			float y = 2.1 * sin(v * PI) * sin(u * 2 * PI);
			float z = 2.1 * cos(v * PI);

			glTexCoord2f(u, v);
			glVertex3f(x, y, z);

			u = static_cast<float>(i) / 10;
			v = static_cast<float>(j + 1) / 10;

			x = 2.1 * sin(v * PI) * cos(u * 2 * PI);
			y = 2.1 * sin(v * PI) * sin(u * 2 * PI);
			z = 2.1 * cos(v * PI);

			glTexCoord2f(u, v);
			glVertex3f(x, y, z);
		}
	}
	glEnd();

	// Disable texture mapping
	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}
void drawMoon(float scale, GLuint textureID) {
	glPushMatrix();



	glRotatef(-droptowerangle, 0.0, 0.0, 1.0);


	glPushMatrix();
	glRotatef(90, 1.0, 0.0, 0.0);
	glTranslatef(-2.1, 1.15, 0.2);
	drawLonelyAstronaut();
	glPopMatrix();
	// Translate to the position

	glScalef(scale, scale, scale);

	// Enable texture mapping
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID);  // Assuming textureID is the ID of your sphere texture

	// Draw the sphere with texture coordinates
	glBegin(GL_QUAD_STRIP);
	for (int j = 0; j <= 10; j++) {
		for (int i = 0; i <= 10; i++) {
			float u = static_cast<float>(i) / 10;
			float v = static_cast<float>(j) / 10;

			// Use gluSphere to get the vertices of the sphere
			float x = 2.1 * sin(v * PI) * cos(u * 2 * PI);
			float y = 2.1 * sin(v * PI) * sin(u * 2 * PI);
			float z = 2.1 * cos(v * PI);

			glTexCoord2f(u, v);
			glVertex3f(x, y, z);

			u = static_cast<float>(i) / 10;
			v = static_cast<float>(j + 1) / 10;

			x = 2.1 * sin(v * PI) * cos(u * 2 * PI);
			y = 2.1 * sin(v * PI) * sin(u * 2 * PI);
			z = 2.1 * cos(v * PI);

			glTexCoord2f(u, v);
			glVertex3f(x, y, z);
		}
	}
	glEnd();

	// Disable texture mapping
	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}
void drawUFO() {
	glPushMatrix();

	// Move to the UFO position
	
	//glRotatef(ufoangle, 0.0, 1.0, 0.0);
	glScaled(4.5, 4.5, 4.5);
	
	
	glTranslatef(-2.8, 0.75, 0.23);
	glTranslatef(0.0, ufomovement, 0.0);
	
	glColor3f(0.3, 0.3, 0.3);
	ufo.Draw();





	glPopMatrix();
}
void drawUFO2() {
	glPushMatrix();

	// Move to the UFO position

	//glRotatef(ufoangle, 0.0, 1.0, 0.0);
	glScaled(4.5, 4.5, 4.5);


	glTranslatef(-3.5, 0.75, 0.0);
	glTranslatef(0.0, ufomovement2, 0.0);

	glColor3f(0.3, 0.3, 0.3);
	ufo.Draw();





	glPopMatrix();
}


void drawSpaceshipTank() {
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(gluNewQuadric(), 0.65, 0.65, 3.5, 10, 5);

	glPushMatrix();

	glTranslatef(0.0, 0.0, 3.5);
	glRotatef(90, 1.0, 0.0, 0.0);

	drawCone(0.65, 0.65, 10, 10);
	glPopMatrix();

	glPopMatrix();

}
void drawSpaceshipBooster() {
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(gluNewQuadric(), 0.45, 0.45, 2.5, 10, 5);

	glPushMatrix();

	glTranslatef(0.0, 0.0, 2.5);
	glRotatef(90, 1.0, 0.0, 0.0);

	drawCone(0.45, 0.45, 10, 10);
	glPopMatrix();

	glPopMatrix();

}

void drawSpaceshipShuttle() {
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(gluNewQuadric(), 0.5, 0.5, 2.0, 10, 5);

	glPushMatrix();

	glTranslatef(0.0, 0.0, 2.0);
	glRotatef(90, 1.0, 0.0, 0.0);
	drawCone(0.5, 0.5, 10, 10);
	glPopMatrix();

	glPopMatrix();

}
void drawSpaceShip() {
	glPushMatrix();
	//glRotatef(droptowerangle, 0.0, 1.0, 0.0);
	//orange fuel tank
	glScaled(0.05, 0.05, 0.05);
	spaceship.Draw();

	glPopMatrix();
}

void rotatealien(int value) {
	alienrotation += 10;
	glutPostRedisplay();
}
bool hit = false;

void updateLightPosition() {
	angle += 0.025f;  // Adjust the rotation speed as needed

	// Update the position based on the angle
	GLfloat position[] = { 5.0f * cos(angle), 6.0f, 5.0f * sin(angle), 1.0f };

	// Update the direction based on the angle
	GLfloat direction[] = { -sin(angle), -1.0f, -cos(angle) };

	// Set the new position and direction
	glLightfv(GL_LIGHT0, GL_POSITION, position);
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, direction);
}

bool hit2 = true;
void update(int value) {
	
	droptowerangle -= 2.5;
	ufoangle -= 2.5;

	if (level2 == false) {
		updateLightPosition();
		lightvar = 1.0f;  // Adjust the speed of oscillation as needed

		// Calculate a sine function to create an oscillating effect
		if (intensityFactor < 3.0 && hit2 == true) {
			intensityFactor += 0.1 * lightvar;
		}
		if (intensityFactor > 3) {
			hit2 = false;
		}
		if (hit2 == false) {
			intensityFactor -= 0.1 * lightvar;
		}
		if (intensityFactor < 0) {
			hit2 = true;
		}
	}
	else if (level2 == true) {

	}


	glutPostRedisplay();
	//glutTimerFunc(250, update, 0);
}

void update3(int value) {
	ufomovement += 0.05;
	glutPostRedisplay();
}
void update4(int value) {
	ufomovement2 -= 0.05;
	glutPostRedisplay();
}
void update5(int value) {
	spaceshipmovement += 0.04;
	glutPostRedisplay();
}

void changescene(int value) {
	level2 = true;
}
void changescene2(int value) {
	won = true;
}
bool doonce2 = false;
void drawlose() {
	gameover = true;
	bool depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_TEST);

	bool lightingEnabled = glIsEnabled(GL_LIGHTING);
	// Disable lighting for fixed elements
	glDisable(GL_LIGHTING);

	// Set up orthographic projection
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// Draw background
	glColor3f(1.0, 0.0, 0.0);
	glBegin(GL_QUADS);
	glVertex2f(0, 0);
	glVertex2f(0, glutGet(GLUT_WINDOW_HEIGHT));
	glVertex2f(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
	glVertex2f(glutGet(GLUT_WINDOW_WIDTH), 0);
	glEnd();

	if (depthTestEnabled) {
		glEnable(GL_DEPTH_TEST);
	}
	glPushMatrix();
	glColor3f(1.0, 1.0, 1.0);
	glRasterPos2f(620, 500);
	
	std::string overText = "GAME OVER";

	for (size_t i = 0; i < overText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, overText[i]);
	}
	glPopMatrix();

	// Restore the lighting state
	if (lightingEnabled) {
		glEnable(GL_LIGHTING);
	}
	if (doonce2 == true) {
		PlaySound(TEXT("lose.wav"), NULL, SND_FILENAME | SND_SYNC);
	}
	else {
		doonce2 = true;	
	}

}


void drawWin() {
	gameover = true;
	bool depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_TEST);

	bool lightingEnabled = glIsEnabled(GL_LIGHTING);
	// Disable lighting for fixed elements
	glDisable(GL_LIGHTING);

	// Set up orthographic projection
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// Draw background
	glColor3f(0.0, 0.8, 0.0);
	glBegin(GL_QUADS);
	glVertex2f(0, 0);
	glVertex2f(0, glutGet(GLUT_WINDOW_HEIGHT));
	glVertex2f(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
	glVertex2f(glutGet(GLUT_WINDOW_WIDTH), 0);
	glEnd();

	if (depthTestEnabled) {
		glEnable(GL_DEPTH_TEST);
	}
	glPushMatrix();
	glColor3f(1.0, 1.0, 1.0);
	glRasterPos2f(480, 500);

	std::string overText = "Thanks for Playing 'When Stars Align'";

	for (size_t i = 0; i < overText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, overText[i]);
	}
	glRasterPos2f(480, 470);

	std::string over2Text = "Thankfully, the astronaut made it home!";

	for (size_t i = 0; i < over2Text.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, over2Text[i]);
	}
	glPopMatrix();

	// Restore the lighting state
	if (lightingEnabled) {
		glEnable(GL_LIGHTING);
	}
	if (wonmusic == true) {
		PlaySound(TEXT("win.wav"), NULL, SND_FILENAME | SND_SYNC);
	}
	else {
		wonmusic = true;
	}
}

void drawGasCans() {
	for (int i = 0; i<4; i++){
		if (gascans[i].collected == false) {
			glPushMatrix();
			glTranslatef(gascans[i].x, 0.0, gascans[i].z);
			glScalef(0.5, 0.5, 0.5);
			glColor3f(1.0, 1.0, 1.0);
			glRotatef(-30, 0.0, 1.0, 0.0);
			glRotatef(-90, 1.0, 0.0, 0.0);
			gascan.Draw();
			glPopMatrix();
		}	

	}
	
	
}
void drawoxygentanks() {
	for (int i = 0; i < 5; i++) {
		if (oxygentanks[i].collected == false) {
			glPushMatrix();
			glTranslatef(oxygentanks[i].x, 0.0, oxygentanks[i].z);
			glScalef(0.5, 0.5, 0.5);
			glColor3f(1.0, 1.0, 1.0);
			//glRotatef(-30, 0.0, 1.0, 0.0);
			//glRotatef(-90, 1.0, 0.0, 0.0);
			oxygen.Draw();
			glPopMatrix();
		}

	}


}
void loadwreck() {
	wreckage[0].x = 0.5;
	wreckage[0].z = 0.6;
	wreckage[0].hit = false;

	wreckage[1].x = 0.7;
	wreckage[1].z = -0.6;
	wreckage[1].hit = false;

	wreckage[2].x = -0.9;
	wreckage[2].z = 2.2;
	wreckage[2].hit = false;

	wreckage[3].x = 2.4;
	wreckage[3].z = -2.0;
	wreckage[3].hit = false;
}
void loadObstacles() {
	obstacles[0].x = 0.5;
	obstacles[0].z = 0.6;
	obstacles[0].hit = false;

	obstacles[1].x = 0.7;
	obstacles[1].z = -0.6;
	obstacles[1].hit = false;

	obstacles[2].x = -0.9;
	obstacles[2].z = 2.2;
	obstacles[2].hit = false;

	obstacles[3].x = 1.6;
	obstacles[3].z = 3.0;
	obstacles[3].hit = false;
}

void drawObstacles(){
	for (int i = 0; i < 4; i++) {
		//if (obstacles[i].hit == false) 
		{
			glPushMatrix();
			glTranslatef(obstacles[i].x, 0.0, obstacles[i].z);
			glScalef(0.01, 0.025, 0.01);
			glColor3f(1.0, 1.0, 1.0);
			rubble.Draw();
			glPopMatrix();
		}
	}
	
	
}
void drawWreck() {
	for (int i = 0; i < 4; i++) {

		{
			glPushMatrix();
			glTranslatef(wreckage[i].x, 0.0, wreckage[i].z);
			glScalef(0.01, 0.025, 0.01);
			glColor3f(1.0, 1.0, 1.0);
			rubble.Draw();
			glPopMatrix();
		}
	}


}



void loadgascans() {
	gascans[0].x = 0.0;
	gascans[0].z = 2.0;
	gascans[0].collected = false;

	gascans[1].x = 1.5;
	gascans[1].z = 0.0;
	gascans[1].collected = false;

	gascans[2].x = 1.0;
	gascans[2].z = 3.0;
	gascans[2].collected = false;

	gascans[3].x = -1.5;
	gascans[3].z = -0.5;
	gascans[3].collected = false;

	/*gascans[4].x = 1.0;
	gascans[4].z = 1.0;
	gascans[4].collected = false;*/
}
void loadtires() {
	
	tires[0].x = 2.0;
	tires[0].z = -1.5;

	tires[1].x = -1.0;
	tires[1].z = 1.5;
}
void loadoxygentanks() {
		oxygentanks[0].x = 0.0;
	oxygentanks[0].z = 2.0;
	oxygentanks[0].collected = false;

	oxygentanks[1].x = 1.5;
	oxygentanks[1].z = 0.0;
	oxygentanks[1].collected = false;

	oxygentanks[2].x = 1.0;
	oxygentanks[2].z = -2.0;
	oxygentanks[2].collected = false;

	oxygentanks[3].x = -1.5;
	oxygentanks[3].z = -0.5;
	oxygentanks[3].collected = false;
		
}


void checkForCollisionsGasCans() {
	for (int i = 0; i < 5; i++) {
		float dist = sqrt(pow(astronautx - gascans[i].x, 2) + pow(astronautz - gascans[i].z, 2));
		if (dist < 0.45 &&  gascans[i].collected == false) {
			score += 50;
				PlaySound(TEXT("collectable.wav"), NULL, SND_FILENAME | SND_SYNC);
				
				gascans[i].collected = true;
				PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	}
}
void checkForCollisionsOxygen() {
	for (int i = 0; i < 5; i++) {
		float dist = sqrt(pow(astronaut2x - oxygentanks[i].x, 2) + pow(astronaut2z - oxygentanks[i].z, 2));
		if (dist < 0.45 && oxygentanks[i].collected == false) {
			score += 50;
			PlaySound(TEXT("collectable.wav"), NULL, SND_FILENAME | SND_SYNC);

			oxygentanks[i].collected = true;
			PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	}
}
void checkForCollisionsTires() {
	for (int i = 0; i < 2; i++) {
		float dist = sqrt(pow(astronaut2x - tires[i].x, 2) + pow(astronaut2z - tires[i].z, 2));
		if (dist < 0.45 && tires[i].collected == false) {
			PlaySound(TEXT("collectable.wav"), NULL, SND_FILENAME | SND_SYNC);
			tires[i].collected = true;
			PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	}
}
void checkForCollisionsEngine() {
		float dist = sqrt(pow(astronaut2x - (-0.8), 2) + pow(astronaut2z - (-1.0), 2));
		if (dist < 0.45 && enginecollected == false) {
			PlaySound(TEXT("collectable.wav"), NULL, SND_FILENAME | SND_SYNC);

			enginecollected = true;
			PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	
}
void checkForCollisionsObstacles() {
	for (int i = 0; i < 4; i++) {
		float dist = sqrt(pow(astronautx - obstacles[i].x, 2) + pow(astronautz - obstacles[i].z, 2));
		if (dist < 0.45 && obstacles[i].hit == false) {
			health -= 1;
			PlaySound(TEXT("smack.wav"), NULL, SND_FILENAME | SND_SYNC);
			
			obstacles[i].hit = true;
			PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	}
		
}

void checkForCollisionsWreckage() {
	for (int i = 0; i < 4; i++) {
		float dist = sqrt(pow(astronaut2x - wreckage[i].x, 2) + pow(astronaut2z - wreckage[i].z, 2));
		if (dist < 0.45 && wreckage[i].hit == false) {
			health -= 1;
			PlaySound(TEXT("smack.wav"), NULL, SND_FILENAME | SND_SYNC);

			wreckage[i].hit = true;
			PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
	}

}

void print(int x, int y, char* string)
{
	int len, i;

	//set the position of the text in the window using the x and y coordinates
	glRasterPos2f(x, y);

	//get the length of the string to display
	len = (int)strlen(string);

	//loop to display character by character
	for (i = 0; i < len; i++)
	{
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, string[i]);
	}
}

void drawPlayerScore() {
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);

	// Draw Score
	glRasterPos2f(50, 820);
	std::string scoreText = "Score: " + std::to_string(score);

	for (size_t i = 0; i < scoreText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, scoreText[i]);
	}

	// Draw Health
	glRasterPos2f(50, 850);
	std::string healthText = "Health: " + std::to_string(health);

	for (size_t i = 0; i < healthText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, healthText[i]);
	}

	// Draw Time
	glRasterPos2f(50, 880);
	std::string timeText = "Time: " + std::to_string(gametime) + "s";

	for (size_t i = 0; i < timeText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, timeText[i]);
	}

	// line 1
	glRasterPos2f(500, 880);
	std::string line1Text = "ATTENTION SPACE VOYAGER! you MUST go back to your home planet!";

	for (size_t i = 0; i < line1Text.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line1Text[i]);
	}

	int counter = 0;
	for (int i = 0; i < 5; i++) {
		if (gascans[i].collected == true) {
			counter++;
		}
	}
	if (counter >= 4) {
		// line 2
		glRasterPos2f(500, 830);
		std::string line2Text = "You have enough fuel. BOARD THE UFO NOW!!!!";

		for (size_t i = 0; i < line2Text.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line2Text[i]);
		}
	}
	else {
		// line 3
		glRasterPos2f(500, 830);
		std::string line3Text = "Quick! collect all the fuel cans and board the ufo!!!";

		for (size_t i = 0; i < line3Text.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line3Text[i]);
		}
	}
	
	
	

	glPopMatrix();
}

void drawPlayerScore2() {
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);

	// Draw Score
	glRasterPos2f(50, 820);
	std::string scoreText = "Score: " + std::to_string(score);

	for (size_t i = 0; i < scoreText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, scoreText[i]);
	}

	// Draw Health
	glRasterPos2f(50, 850);
	std::string healthText = "Health: " + std::to_string(health);

	for (size_t i = 0; i < healthText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, healthText[i]);
	}

	// Draw Time
	glRasterPos2f(50, 880);
	std::string timeText = "Time: " + std::to_string(gametime) + "s";

	for (size_t i = 0; i < timeText.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, timeText[i]);
	}

	// line 1
	glRasterPos2f(500, 890);
	std::string line1Text = "SPACE VOYAGER! YOURE ALMOST THERE!!";

	for (size_t i = 0; i < line1Text.length(); ++i) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line1Text[i]);
	}
	//done collecting VVVVVVVVVVVVVVVVVVVVVVVVVV
	if (lvl2complete == true) {
		// line 2
		glRasterPos2f(500, 870);
		std::string line2Text = "You have collected all the parts!";

		for (size_t i = 0; i < line2Text.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line2Text[i]);
		}
		// line 3
		glRasterPos2f(500, 850);
		std::string line3Text = "You can now build your spaceship!";

		for (size_t i = 0; i < line3Text.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line3Text[i]);
		}
		// line 4
		glRasterPos2f(500, 830);
		std::string line4Text = "ITS TIME TO GO HOME!";

		for (size_t i = 0; i < line4Text.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line4Text[i]);
		}
	}	




	//still collecting VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
	if (lvl2complete == false) {
		// collection line
		glRasterPos2f(500, 870);
		std::string collectText = "You need to collect:";

		for (size_t i = 0; i < collectText.length(); ++i) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, collectText[i]);
		}

		int oxygencounter = 5;
		for (int i = 0; i < 5; i++) {
			if (oxygentanks[i].collected == true) {
				oxygencounter--;
			}
		}
		if (oxygencounter > 0) {
			// line 2
			glRasterPos2f(500, 850);
			std::string line2Text = std::to_string(oxygencounter) + " Oxygen tanks";

			for (size_t i = 0; i < line2Text.length(); ++i) {
				glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line2Text[i]);
			}
		}

		int tirecounter = 2;
		for (int i = 0; i < 2; i++) {
			if (tires[i].collected == true) {
				tirecounter--;
			}
		}
		if (tirecounter > 0) {
			// tiretext
			glRasterPos2f(500, 830);
			std::string tireText = std::to_string(tirecounter) + " Tires";
			for (size_t i = 0; i < tireText.length(); ++i) {
				glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, tireText[i]);
			}
		}
		if (enginecollected == false) {
			// engine text
			glRasterPos2f(500, 810);
			std::string engineText = "1 engine";
			for (size_t i = 0; i < engineText.length(); ++i) {
				glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, engineText[i]);
			}
		}
	}
	




	glPopMatrix();
}
void drawShuttle() {
		glPushMatrix();
		glTranslatef(1.0, 1.5, 4.5);
	glRotatef(-45, 1.0, 0.0, 0.0);
	glScalef(0.5, 0.5, 0.5);
	glTranslatef(0.0, 0.0, spaceshipmovement);
	glColor3f(2.0, 1.0, 4.0);
	shuttle.Draw();
	glPopMatrix();
}
void drawEngine() {
	glPushMatrix();
	
	//glRotatef(-90, 1.0, 0.0, 0.0);
		glTranslatef(-0.8, 0.2, -1.0);
	glScalef(0.001,0.001, 0.001);
	

	glColor3f(1.0, 1.0, 1.0);
	engine.Draw();
	glPopMatrix();

}

void drawTire() {
	glPushMatrix();

	for (int i = 0; i < 2; i++) {
		if (tires[i].collected == false) {
			glPushMatrix();
			glTranslatef(tires[i].x, 0.02, tires[i].z);
			glRotatef(-90, 0.0, 0.0, 1.0);
			glScalef(0.003, 0.003, 0.003);
			glColor3f(1.0, 1.0, 1.0);
			tire.Draw();
			glPopMatrix();
		}

	}
	glPopMatrix();	
}
void drawMonster() {
	glPushMatrix();
	glScalef(0.05, 0.05, 0.05);
	glColor3f(1.0, 1.0, 1.0);
	monster.Draw();
	glPopMatrix();
}





//=======================================================================
// Display Function
//=======================================================================
void myDisplay(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
	gluLookAt(0.0f, 10.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
	

	// Enable lighting and other necessary OpenGL states
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	GLfloat lightIntensity[] = { 0.7, 0.7, 0.7, 1.0f };
	GLfloat lightPosition[] = { 0.0f, 100.0f, 0.0f, 0.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightIntensity);

	glEnable(GL_LIGHT1);


	// Draw Ground
	RenderGround();

	
	
	


	//sky box
	glPushMatrix();

	GLUquadricObj* qobj;
	qobj = gluNewQuadric();
	glTranslated(50, 0, 0);
	glRotated(90, 1, 0, 1);
	glBindTexture(GL_TEXTURE_2D, tex);
	gluQuadricTexture(qobj, true);
	gluQuadricNormals(qobj, GL_SMOOTH);
	gluSphere(qobj, 100, 100, 100);
	gluDeleteQuadric(qobj);


	glPopMatrix();
	

	if (health <= 0 || gametime<= 0) {
		drawlose();
	}
	if (won == true) {
		drawWin();
	}


	if (level2 == false && gameover == false) {
		//newVVVVVVVVVVVVVVVVVVVVVV
		setupCamera();
		setupLights();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		// Draw the skybox
		glPushMatrix();
		glColor3f(1.0f, 1.0f, 1.0f);

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, textureID);

		glBegin(GL_QUADS);

		// Front face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, -50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, -50.0f);

		// Back face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);

		// Left face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, -50.0f);

		// Right face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(50.0f, 50.0f, -50.0f);

		// Top face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, 50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, 50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);

		// Bottom face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, -50.0f, 50.0f);

		glEnd();

		glDisable(GL_TEXTURE_2D);
		glPopMatrix();


		glPushMatrix();
		glColor3f(0.02f, 0.06f, 0.12f);
		drawFloor(0.02);
		glPopMatrix();

		glPushMatrix();
		glRotated(90, 0, 0, 1.0);
		glTranslated(-0.25, 0.0, 0.0);

		drawWall1(0.02);
		glPopMatrix();

		
		if (goalcollected == false) {
			glutTimerFunc(20, rotatealien, 0);
			glPushMatrix();
			glTranslatef(-2.5, 0.1, 2.0);
			glPushMatrix();
			glRotatef(alienrotation, 0.0, 1.0, 0.0);
			drawAlien();
			glPopMatrix();
			//glTranslatef(-0.2, -0.1, -2.0);
			glPopMatrix();


		}



		if (astronautx < -2.2 && (astronautz > 0.5 && astronautz < 1.5)) {
			int counter = 0;
			for (int i = 0; i < 5; i++) {
				if (gascans[i].collected == true) {
					counter++;
				}
			}
			if (counter >= 4) {
				moveufo = true;
				camera.eye = Vector3f(9.0f, 5.0f, 0.0f);
				glutTimerFunc(4500, changescene, 0);
			}

		}
		else {
			glPushMatrix();
			glTranslatef(astronautx, 0.0f, astronautz);
			drawAstronaut();
			glPopMatrix();
		}

		//gas cans
		checkForCollisionsGasCans();
		drawGasCans();


		//rubble
		checkForCollisionsObstacles();
		drawObstacles();

		



		

		//planet 2
		glPushMatrix();
		glScaled(2.2, 2.2, 2.2);
		glRotatef(180, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		glTranslatef(22.8, 8.5, 3.0);
		glColor3f(1.0, 1.0, 1.0);
		drawDropSphere(1.0, textureID3);
		glPopMatrix();

		

		/*glPushMatrix();
		glTranslatef(-3.8, 2.0, 1.0);
		glRotatef(180, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		drawDropSphere(0.3, textureID2);
		glPopMatrix();

		drawDropTower();*/
		glPushMatrix();
		glRotatef(180, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		glTranslatef(22.8, -5.5, 1.0);
		glColor3f(1.0, 1.0, 1.0);
		drawDropSphere(1.0, textureID2);
		glPopMatrix();

		drawUFO();
		glPopMatrix();



		//moon & astronaut & flag
		glPushMatrix();
		glTranslatef(-0.8, 1.5, 5.0);
		//glRotatef(90, 0.0, 0.0, 1.0);
		glRotatef(180, 0.0, 1.0, 0.0);


		//moon
		glPushMatrix();
		glRotatef(90, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		drawMoon(0.6, textureID4);


		glPopMatrix();
		glPopMatrix();

		//spaceship
		glPushMatrix();
		glRotatef(-droptowerangle, 0.0, 1.0, 0.0);
		glRotatef(50, 0.0, 1.0, 0.0);
		glRotatef(45, 1.0, 0.0, 0.0);
		glTranslatef(0.5, -2.9, -10.0);

		drawSpaceShip();

		glPopMatrix();

		glPopMatrix();


		if (animate) {
			glutTimerFunc(20, update, 0);
		}
		if (moveufo) {
			glutTimerFunc(20, update3, 0);
		}
		//alien \/
		//glTranslatef(0.2, 0.1, 2.0);

		//astronaut\/
		//glTranslatef(2.1, 0.45, 0.2);
		if (astronautz >= 1.7 && astronautz <= 1.9) {

			if (astronautx >= -2.0 && astronautx <= -1.8 && goalcollected == false) {
				PlaySound(TEXT("collectable.wav"), NULL, SND_FILENAME | SND_SYNC);
				PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
				goalcollected = true;
			}
		}

		bool depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);

		// Disable depth testing for rendering the background
		glDisable(GL_DEPTH_TEST);
		
		// Save the lighting state
		bool lightingEnabled = glIsEnabled(GL_LIGHTING);

		// Disable lighting for fixed elements
		glDisable(GL_LIGHTING);

		// Set up orthographic projection
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		// Draw background
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, textureID7);
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(0, 0.85* glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(0.0f, 0.0f); glVertex2f(0, glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(1.0f, 0.0f); glVertex2f(glutGet(GLUT_WINDOW_WIDTH),  glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(1.0f, 1.0f); glVertex2f(glutGet(GLUT_WINDOW_WIDTH), 0.85* glutGet(GLUT_WINDOW_HEIGHT));
		glEnd();
		glDisable(GL_TEXTURE_2D);

		if (depthTestEnabled) {
			glEnable(GL_DEPTH_TEST);
		}

		// Render fixed elements (e.g., score) at a fixed screen position
		drawPlayerScore();

		// Restore the lighting state
		if (lightingEnabled) {
			glEnable(GL_LIGHTING);
		}
		
	}
	else if (level2 == true && gameover == false) {
		setupCamera();
		setupLights();
		glEnable(GL_LIGHT2);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		// Draw the skybox
		glPushMatrix();
		glColor3f(1.0f, 1.0f, 1.0f);

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, textureID5);

		glBegin(GL_QUADS);

		// Front face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, -50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, -50.0f);

		// Back face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);

		// Left face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, -50.0f);

		// Right face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(50.0f, 50.0f, -50.0f);

		// Top face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, 50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, 50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, 50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, 50.0f, 50.0f);

		// Bottom face
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(50.0f, -50.0f, -50.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(50.0f, -50.0f, 50.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-50.0f, -50.0f, 50.0f);
		glEnd();

		glDisable(GL_TEXTURE_2D);
		glPopMatrix();

		glPushMatrix();
		drawUFO2();
		glPopMatrix();
	



		int oxygencounter = 5;
		for (int i = 0; i < 5; i++) {
			if (oxygentanks[i].collected == true) {
				oxygencounter--;
			}
		}
		int tirecounter = 2;
		for (int i = 0; i < 2; i++) {
			if (tires[i].collected == true) {
				tirecounter--;
			}
		}
		if (oxygencounter <= 0 && tirecounter <= 0 && enginecollected == true) {
			lvl2complete = true;
		}

		

		

		//planet 2
		glPushMatrix();
		glScaled(2.2, 2.2, 2.2);
		glRotatef(180, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		glTranslatef(22.8, 8.5, 3.0);
		glColor3f(1.0, 1.0, 1.0);
		drawDropSphere(1.0, textureID3);
		glPopMatrix();

		//planet 3
		glPushMatrix();
		glRotatef(180, 0.0, 1.0, 0.0);
		glRotatef(-90, 1.0, 0.0, 0.0);
		glTranslatef(22.8, -5.5, 1.0);
		glColor3f(1.0, 1.0, 1.0);
		drawDropSphere(1.0, textureID2);
		glPopMatrix();

		glPushMatrix();
		glTranslatef(-2.8, 0.0, -2.0);
		glRotatef(-45, 0.0, 1.0, 0.0);
		drawMonster();
		glPopMatrix();

		glPushMatrix();
		glTranslatef(-2.8, 0.0, 2.0);
		glRotatef(135, 0.0, 1.0, 0.0);
		drawMonster();
		glPopMatrix();

		checkForCollisionsEngine();
		if (enginecollected == false) {
		
			drawEngine();
		}
		drawShuttle();

		checkForCollisionsOxygen();
		drawoxygentanks();

		//tires
		checkForCollisionsTires();
		drawTire();

		checkForCollisionsWreckage();
		drawWreck();

		glPushMatrix();
		if (ufomovement2 > 0.0) {
			glutTimerFunc(20, update4, 0);

		}
		else {
			drawlvl2astro = true;
		}
		if (playedlvl2music == false) {

			camera.eye = Vector3f(-1.6f, 1.8f, 0.0f);
			camera.center = Vector3f(-10.0f, 0.8f, 0.0f);

			PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);
			playedlvl2music = true;
		}
		glPopMatrix();




		if (astronaut2z >= 2.4) {

			if (astronaut2x > 0.8 && astronaut2x < 1.8 && lvl2complete == true && lvl2win == false) {
				drawlvl2astro2 = false;
				PlaySound(TEXT("band.wav"), NULL, SND_FILENAME | SND_ASYNC);
				lvl2win = true;
				camera.eye = Vector3f(9.0f, 5.0f, 0.0f);
				camera.center = Vector3f(-10.0f, 3.8f, 5.0f);
				
			}
		}

		if (lvl2win) {
			glutTimerFunc(20, update5, 0);
			glutTimerFunc(6500, changescene2, 0);
		}

		



		if (drawlvl2astro) {
			glPushMatrix();
			glTranslatef(astronaut2x, 0.0f, astronaut2z);
			drawAstronaut2();
			glPopMatrix();
		}

		glPushMatrix();
		glColor3f(1.0f, 1.0f, 1.0f);
		
		drawFloor2(0.02);
	
		glPopMatrix();

		glutTimerFunc(20, update, 0);


		bool depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);

		// Disable depth testing for rendering the background
		glDisable(GL_DEPTH_TEST);

		// Save the lighting state
		bool lightingEnabled = glIsEnabled(GL_LIGHTING);

		// Disable lighting for fixed elements
		glDisable(GL_LIGHTING);

		// Set up orthographic projection
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		// Draw background
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, textureID7);
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(0, 0.85 * glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(0.0f, 0.0f); glVertex2f(0, glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(1.0f, 0.0f); glVertex2f(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
		glTexCoord2f(1.0f, 1.0f); glVertex2f(glutGet(GLUT_WINDOW_WIDTH), 0.85 * glutGet(GLUT_WINDOW_HEIGHT));
		glEnd();
		glDisable(GL_TEXTURE_2D);

		if (depthTestEnabled) {
			glEnable(GL_DEPTH_TEST);
		}

		// Render fixed elements (e.g., score) at a fixed screen position
		drawPlayerScore2();

		// Restore the lighting state
		if (lightingEnabled) {
			glEnable(GL_LIGHTING);
		}

		
	}


	glFlush();



	glutSwapBuffers();
}

Vector3f currentcenter = camera.getCenter();
Vector3f updatedcenter = camera.getCenter();


//=======================================================================
// Keyboard Function
//=======================================================================
void myKeyboard(unsigned char button, int x, int y)
{
	float d = 0.01;

	switch (button) {
	case 'w':
		camera.moveY(d);
		break;
	case 's':
		camera.moveY(-d);
		break;
	case 'a':
		camera.moveX(d);
		break;
	case 'd':
		camera.moveX(-d);
		break;
	case 'q':
		camera.moveZ(d);
		break;
	case 'e':
		camera.moveZ(-d);
		break;

	case '8':
		astronautx -= 0.05;
		rotation = -90.0f;

		if (level2) {
			astronaut2x -= 0.05;
		}

		if (firstperson) {
			if (level2) {
				camera.center = Vector3f(-10.0f, 0.8f, astronaut2z);
			}
			else{
				camera.center = Vector3f(-10.0f, 0.8f, astronautz);
			}		
			currentcenter = camera.getCenter();
			camera.center = Vector3f(currentcenter.x, 0.8f, currentcenter.z);
			camera.moveZ(0.05);
			updatedcenter = camera.getCenter();
			camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
		}
		else if (firstperson == false) {
			currentcenter = camera.getCenter();
			camera.center = Vector3f(currentcenter.x, 1.8f, currentcenter.z);
			camera.moveZ(0.05);
			updatedcenter = camera.getCenter();
			camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
		}


		break;
	case '4':
		rotation = 0.0f;
		astronautz += 0.05;
		
			if (firstperson== true) {
				if (level2) {
					camera.center = Vector3f(astronaut2x, 0.8f, 10.0f);
				}
				else {
					camera.center = Vector3f(astronautx, 0.8f, 10.0f);
				}
				
				currentcenter = camera.getCenter();
				camera.center = Vector3f(currentcenter.x, 0.8f, currentcenter.z);
				camera.moveZ(0.05);
				updatedcenter = camera.getCenter();
				camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
			}
			else if (firstperson == false) {
				camera.moveX(0.05);
			}
			if (level2) {
				astronaut2z += 0.05;
			}
			
	

		break;
	case '5':
		astronautx += 0.05;
		rotation = 90.0f;
		if (firstperson) {
			if (level2) {
				camera.center = Vector3f(10.0f, 0.8f, astronaut2z);
			}
			else {
				camera.center = Vector3f(10.0f, 0.8f, astronautz);
			}
			
			currentcenter = camera.getCenter();
			camera.center = Vector3f(currentcenter.x, 0.8f, currentcenter.z);
				camera.moveZ(0.05);
			updatedcenter = camera.getCenter();
			camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
		}
		else if (firstperson == false) {
			currentcenter = camera.getCenter();
			camera.center = Vector3f(currentcenter.x, 1.8f, currentcenter.z);
			camera.moveZ(-0.05);
			updatedcenter = camera.getCenter();
			camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
		}
		if (level2) {
				astronaut2x += 0.05;
				printf ("astronaut2x: %f\n", astronaut2x);
				printf ("astronaut2z: %f\n", astronaut2z);
		}

		break;
	case '6':
		astronautz -= 0.05;
		rotation = 180.0f;
		if (firstperson) {
			if (level2) {
				camera.center = Vector3f(astronaut2x, 0.8f, -10.0f);
			}
			else {
				camera.center = Vector3f(astronautx, 0.8f, -10.0f);
			}
			
			currentcenter = camera.getCenter();
			camera.center = Vector3f(currentcenter.x, 0.8f, currentcenter.z);
			if (firstperson) {
				camera.moveZ(0.05);
			}
			updatedcenter = camera.getCenter();
			camera.center = Vector3f(updatedcenter.x, currentcenter.y, updatedcenter.z);
		}
		else if (firstperson == false) {
			camera.moveX(-0.05);
		}
			
			
			if (level2) {
				astronaut2z -= 0.05;
			}
				break;

	case 'z':
		camera.eye = Vector3f(0.0f, 0.0f, 10.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(0.0f, 1.0f, 0.0f);
		camera.look();
		break;
	case 'x':
		camera.eye = Vector3f(10.0f, 0.0f, 0.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(0.0f, 1.0f, 0.0f);
		camera.look();
		break;
	case 'c':
		camera.eye = Vector3f(0.0f, 10.0f, 0.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(-1.0f, 0.0f, 0.0f);
		camera.look();
		break;
	case 'f':

		break;

	case 'p':
		if (level2 == false)
		{
			animate = true;
				PlaySound(TEXT("band.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
		break;
	case 'o':
		if (level2 == false)
		{
			animate = false;
			PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}
		break;

	case 'v':
		camera.eye = Vector3f(0.0f, 30.0f, -10.0f);
		camera.center = Vector3f(0.0f, 0.0f, -10.0f);
		camera.up = Vector3f(-1.0f, 0.0f, 0.0f);
		camera.look();
		break;
	case 'b':
		firstperson = true;
		if (level2 == false){
		camera.eye = Vector3f(astronautx, 0.8f, astronautz);
		camera.center = Vector3f(2.0f, 0.8f, 1.5f);
		}
		else {
			camera.eye = Vector3f(astronaut2x, 1.3f, astronaut2z);
			camera.center = Vector3f(10.0f, 0.8f, 0.0f);
		}
		camera.look();
		break;
	case 'n':
		firstperson = false;
		if (level2 == false) {
			camera.eye = Vector3f(4.0f, 1.8f, -1.5f);
			camera.center = Vector3f(0.0f, 0.8f, -1.5f);
			//camera.up = Vector3f(-1.0f, 0.0f, 0.0f);
			camera.look();
		}
		else {
			camera.eye = Vector3f(-1.6f, 1.8f, 0.0f);
			camera.center = Vector3f(-10.0f, 0.8f, 0.0f);
		}
		break;



	case GLUT_KEY_ESCAPE:
		exit(EXIT_SUCCESS);

	}
	


	glutPostRedisplay();


}

//=======================================================================
// Motion Function
//=======================================================================
void myMotion(int x, int y)
{
	y = HEIGHT - y;

	if (cameraZoom - y > 0)
	{
		Eye.x += -0.1;
		Eye.z += -0.1;
	}
	else
	{
		Eye.x += 0.1;
		Eye.z += 0.1;
	}

	cameraZoom = y;

	glLoadIdentity();	//Clear Model_View Matrix

	gluLookAt(Eye.x, Eye.y, Eye.z, At.x, At.y, At.z, Up.x, Up.y, Up.z);	//Setup Camera with modified paramters

	GLfloat light_position[] = { 0.0f, 10.0f, 0.0f, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, light_position);

	glutPostRedisplay();	//Re-draw scene 
}

//=======================================================================
// Mouse Function
//=======================================================================
void myMouse(int button, int state, int x, int y)
{
	y = HEIGHT - y;

	if (state == GLUT_DOWN)
	{
		cameraZoom = y;
	}
}

//=======================================================================
// Reshape Function
//=======================================================================
void myReshape(int w, int h)
{
	if (h == 0) {
		h = 1;
	}

	WIDTH = w;
	HEIGHT = h;

	// set the drawable region of the window
	glViewport(0, 0, w, h);

	// set up the projection matrix 
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(fovy, (GLdouble)WIDTH / (GLdouble)HEIGHT, zNear, zFar);

	// go back to modelview matrix so we can move the objects about
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(Eye.x, Eye.y, Eye.z, At.x, At.y, At.z, Up.x, Up.y, Up.z);
}

//=======================================================================
// Assets Loading Function
//=======================================================================
void LoadAssets()
{
	// Loading Model files
	model_house.Load("Models/house/house.3DS");
	model_tree.Load("Models/tree/Tree1.3ds");
	astronaut.Load("Models/astronaut/astronaut.3ds");
	spaceship.Load("Models/spaceship/spaceship.3ds");
	alien.Load("Models/alien/alien.3ds");
	ufo.Load("Models/ufo/ufo.3ds");
	gascan.Load("Models/gascan/gascan.3ds");
	rubble.Load("Models/rubble/rubble.3ds");
	shuttle.Load("Models/shuttle/shuttle.3ds");
	engine.Load("Models/engine/engine.3ds");
	oxygen.Load("Models/oxygen/oxygen.3ds");
	tire.Load("Models/tire/tire.3ds");
	wreck1.Load("Models/wreck1/wreck1.3ds");
	monster.Load("Models/monster/monster.3ds");

	// Loading texture files
	tex_ground.Load("Textures/ground.bmp");
	loadBMP(&tex, "Textures/blu-sky-3.bmp", true);
}




void Keyboard(unsigned char key, int x, int y) {
	float d = 0.01;

	switch (key) {
	case 'w':
		camera.moveY(d);
		break;
	case 's':
		camera.moveY(-d);
		break;
	case 'a':
		camera.moveX(d);
		break;
	case 'd':
		camera.moveX(-d);
		break;
	case 'q':
		camera.moveZ(d);
		break;
	case 'e':
		camera.moveZ(-d);
		break;

	case '8':

		astronautx -= 0.05;
		astronaut2x -= 0.05;
		rotation = -90.0f;

		break;
	case '4':

			rotation = 0.0f;
			astronautz += 0.05;
			astronaut2z += 0.05;

		break;
	case '5':

			astronautx += 0.05;
			rotation = 90.0f;
			astronaut2x += 0.05;

		break;
	case '6':

			astronautz -= 0.05;
			rotation = 180.0f;
			astronaut2z -= 0.05;

		;		break;
	case 'z':
		camera.eye = Vector3f(0.0f, 0.0f, 10.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(0.0f, 1.0f, 0.0f);
		camera.look();
		break;
	case 'x':
		camera.eye = Vector3f(10.0f, 0.0f, 0.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(0.0f, 1.0f, 0.0f);
		camera.look();
		break;
	case 'c':
		camera.eye = Vector3f(0.0f, 10.0f, 0.0f);
		camera.center = Vector3f(0.0f, 0.0f, 0.0f);
		camera.up = Vector3f(-1.0f, 0.0f, 0.0f);
		camera.look();
		break;

	case 'p':
		animate = true;
		PlaySound(TEXT("band.wav"), NULL, SND_FILENAME | SND_ASYNC);
		break;
	case 'o':
		animate = false;
		PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
		break;

	case 'v':
		camera.eye = Vector3f(0.0f, 30.0f, -10.0f);
		camera.center = Vector3f(0.0f, 0.0f, -10.0f);
		camera.up = Vector3f(-1.0f, 0.0f, 0.0f);
		camera.look();
		break;


	case GLUT_KEY_ESCAPE:
		exit(EXIT_SUCCESS);
	}

	glutPostRedisplay();
}
void Special(int key, int x, int y) {
	float a = 1.0;

	switch (key) {
	case GLUT_KEY_UP:
		camera.rotateX(a);
		break;
	case GLUT_KEY_DOWN:
		camera.rotateX(-a);
		break;
	case GLUT_KEY_LEFT:
		camera.rotateY(-a);
		break;
	case GLUT_KEY_RIGHT:
		camera.rotateY(a);
		break;
	}

	glutPostRedisplay();
}

void timer(int value) {
	//alienrotation += 5;

	if (gametime > 0) {
		gametime--;
	}




	glutPostRedisplay();

	glutTimerFunc(1000, timer, 0);
}



//=======================================================================
// Main Function
//=======================================================================
void main(int argc, char** argv)
{
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

	glutInitWindowSize(WIDTH, HEIGHT);

	glutInitWindowSize(1340, 930);

	glutInitWindowPosition(100, 100);

	glutCreateWindow(title);

	glutDisplayFunc(myDisplay);

	glutKeyboardFunc(myKeyboard);

	glutSpecialFunc(Special);

	glutMotionFunc(myMotion);

	glutMouseFunc(myMouse);

	glutReshapeFunc(myReshape);

	loadTexture();

	loadgascans();
	loadObstacles();
	loadoxygentanks();
	loadtires();
	loadwreck();
	

	myInit();

	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);

	LoadAssets();
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);

	glShadeModel(GL_SMOOTH);
	

	glutTimerFunc(1000, timer, 0);

	if (level2 == false) {
		PlaySound(TEXT("theme.wav"), NULL, SND_FILENAME | SND_ASYNC);
	}
	else {
		PlaySound(TEXT("tatooine.wav"), NULL, SND_FILENAME | SND_ASYNC);

	}

	glutMainLoop();
}