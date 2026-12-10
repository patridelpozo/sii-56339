// MundoCliente.cpp: implementation of the CMundoCliente class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include <iostream>
#include "MundoCliente.h"
#include "glut.h"
#include <fcntl.h>
#include <unistd.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include <sys/types.h>
#include <sys/stat.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundoCliente::CMundoCliente()
{
	Init();
}

CMundoCliente::~CMundoCliente()
{
	cliente.Close();
	//close(fd_pipe); //Cerrar tuberia
}

void CMundoCliente::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundoCliente::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundoCliente::OnTimer(int value)
{		
	char cad[200];
	//int bytes = read(fd_pipe, cad, sizeof(cad));
	int bytes = cliente.Receive(cad, sizeof(cad));
	if(bytes > 0) {
    	   sscanf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d", 
		   &esfera.centro.x, &esfera.centro.y, 
		   &jugador1.x1, &jugador1.y1, &jugador1.x2, &jugador1.y2, 
		   &jugador2.x1, &jugador2.y1, &jugador2.x2, &jugador2.y2, 
		   &puntos1, &puntos2);
	}	
	glutPostRedisplay(); // Para forzar a que el cliente redibuje la pantalla con las nuevas coordenadas
	
}

void CMundoCliente::OnKeyboardDown(unsigned char key, int x, int y)
{
	//Enviamos la tecla por la tubería pipe_teclas
	char cad[100];
    	sprintf(cad, "%c", key);
    	//write(fd_pipe_teclas, cad, strlen(cad) + 1);
    	cliente.Send(cad, sizeof(cad));
}

void CMundoCliente::Init()
{
	puntos1=0;
	puntos2=0;
	
	Plano p;
	//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

	//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;

	

	
	
	/*fd_pipe = open("pipe_coor", O_RDONLY);
	if(fd_pipe < 0) {
   		perror("Error al abrir la tuberia de coordenadas en el cliente");
	}
	
	mkfifo("pipe_teclas", 0666);
	fd_pipe_teclas = open("pipe_teclas", O_WRONLY);
	if(fd_pipe_teclas < 0) {
    		perror("No se pudo abrir la tuberia de teclas en el cliente");
	}*/
	
	// Pedir nombre por teclado
	std::cout << "Introduce tu nombre de jugador: ";
	std::cin >> nombre;

	// Conectar al servidor
	char ip[] = "127.0.0.1";
	if (cliente.Connect(ip, 8000) < 0) {
		perror("Error al conectar con el servidor");
		exit(1);
	}

	// Enviar el nombre al servidor
	cliente.Send(nombre, sizeof(nombre));
	
}

