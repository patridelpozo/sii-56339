// MundoServidor.cpp: implementation of the CMundoServidor class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include <iostream>
#include "MundoServidor.h"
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

/*CMundoServidor::CMundoServidor()
{
	Init();
}

CMundoServidor::~CMundoServidor()
{
	if (cliente_conectado) conexion.Close();
	servidor.Close();
	close(fd_pipe);
	close(fd_pipe_in);
	unlink("pipe_coor");
	unlink("pipe_teclas");
}

void CMundoServidor::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150); //ghah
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
void CMundoServidor::OnDraw()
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

void CMundoServidor::OnTimer(int value)
{	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;

	//Mensaje del jugador2
	char mensaje[100];
	sprintf(mensaje, "Jugador 2 marca 1 punto, lleva un total de %d puntos\n", puntos2);
	write(fd_pipe, mensaje, strlen(mensaje)+1);

	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;

	//Mensaje del jugador1
        char mensaje[100];
        sprintf(mensaje, "Jugador 1 marca 1 punto, lleva un total de %d puntos\n", puntos1);
        write(fd_pipe, mensaje, strlen(mensaje)+1);
	}
	
	
	if(puntos1>=3 || puntos2>=3)
	{
	exit(0); //Se cierra logger y tenis
	}
	
	
	
	
	char cad[200];
	sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d\n", 
		esfera.centro.x, esfera.centro.y, 
		jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2, 
		jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2, 
		puntos1, puntos2);
		
	// Envío por tubería a logger y bot
	write(fd_pipe, cad, strlen(cad) + 1);
	
	// Envío por socket al cliente conectado
	if (cliente_conectado) {
		if (conexion.Send(cad, sizeof(cad)) < 0) {
			cliente_conectado = false;
		}
	}
	
	
	glutPostRedisplay();
}

void CMundoServidor::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
}

void* hilo_comandos(void* d)
{
      CMundoServidor* p = (CMundoServidor*) d;
      p->RecibeComandosJugador();
      return NULL;
}

void* hilo_conexion(void* d)
{
	CMundoServidor* p = (CMundoServidor*)d;
	p->EsperaConexion();
	return NULL;
}

void* hilo_bot(void* d)
{
	CMundoServidor* p = (CMundoServidor*)d;
	p->RecibeComandosBot();
	return NULL;
}

void CMundoServidor::EsperaConexion()
{
	conexion = servidor.Accept();
	char nombre_cliente[50];
	if (conexion.Receive(nombre_cliente, sizeof(nombre_cliente)) > 0) {
		std::cout << "Cliente conectado: " << nombre_cliente << std::endl;
		cliente_conectado = true;
		pthread_create(&thid_comandos, NULL, hilo_comandos, this);
	}
}



void CMundoServidor::RecibeComandosJugador()
{
	while (cliente_conectado) {
            char cad[10];
         
            int bytes = conexion.Receive(cad, sizeof(cad));
		if (bytes <= 0) {
			cliente_conectado = false;
			break;
		}
	    unsigned char key = cad[0];
            if(key == 's') jugador1.velocidad.y = -4;
            if(key == 'w') jugador1.velocidad.y = 4;
            if(key == 'p') jugador1.velocidad.y = 0;
            if(key == 'l') jugador2.velocidad.y = -4;
            if(key == 'o') jugador2.velocidad.y = 4;
      }
}

void CMundoServidor::RecibeComandosBot()
{
	while (1) {
		usleep(10);
		char cad[100];
		int n = read(fd_pipe_in, cad, sizeof(cad));
		if (n > 0) {
			unsigned char key;
			sscanf(cad, "%c", &key);
			if (key == 's') jugador1.velocidad.y = -4;
			if (key == 'w') jugador1.velocidad.y = 4;
			if (key == 'p') jugador1.velocidad.y = 0;
			if (key == 'l') jugador2.velocidad.y = -4;
			if (key == 'o') jugador2.velocidad.y = 4;
		}
	}
}

void CMundoServidor::Init()
{
	puntos1=0;
	puntos2=0;
	cliente_conectado=false;
	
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

	
	//Tuberias para logger y bot
	mkfifo("pipe_coor", 0666);
	fd_pipe = open ("pipe_coor", O_RDWR);
	if(fd_pipe<0){
	perror("Error al abrir la tuberia de coordenadas en el servidor");
	}
	
	mkfifo("pipe_teclas", 0666);
	fd_pipe_in = open("pipe_teclas", O_RDWR); 
	if(fd_pipe_in < 0) {
    		perror("No se pudo abrir la tuberia de teclas en el servidor");
	}


	
	// Inicializar socket del servidor
	char ip[] = "127.0.0.1";
	if (servidor.InitServer(ip, 8000) < 0) {
		perror("Error al iniciar servidor de sockets");
		exit(1);
	}

	// Hilo para aceptar conexión del cliente sin bloquear OpenGL
	pthread_create(&thid_conexion, NULL, hilo_conexion, this);

	// Hilo para comandos del bot
	pthread_create(&thid_bot, NULL, hilo_bot, this);*/
	
	
	
	
	
	//MODO CLIENTE MÚLTIPLE P5---------------------------------------------------------------------------
	//Estructura auxiliar para pasar el puntero al mundo y el índice del cliente al hilo
	struct DatosCliente {
		CMundoServidor* mundo;
		int indice;
	};

	CMundoServidor::CMundoServidor()
	{
		Init();
	}

	CMundoServidor::~CMundoServidor()
	{
		pthread_mutex_lock(&mutex_conexiones);
		for (size_t i = 0; i < conexiones.size(); i++) {
			conexiones[i].Close();
		}
		pthread_mutex_unlock(&mutex_conexiones);
		pthread_mutex_destroy(&mutex_conexiones);

		servidor.Close();
		close(fd_pipe);
		close(fd_pipe_in);
		unlink("pipe_coor");
		unlink("pipe_teclas");
	}

	void CMundoServidor::InitGL()
	{
		glEnable(GL_LIGHT0);
		glEnable(GL_LIGHTING);
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_COLOR_MATERIAL);
		
		glMatrixMode(GL_PROJECTION);
		gluPerspective(40.0, 800/600.0f, 0.1, 150);
	}

	void print(char *mensaje, int x, int y, float r, float g, float b)
	{
		glDisable(GL_LIGHTING);

		glMatrixMode(GL_TEXTURE);
		glPushMatrix();
		glLoadIdentity();

		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();

		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glDisable(GL_DEPTH_TEST);
		glDisable(GL_BLEND);
		glColor3f(r, g, b);
		glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT) - 18 - y, 0);
		int len = strlen(mensaje);
		for (int i = 0; i < len; i++) 
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, mensaje[i]);
			
		glMatrixMode(GL_TEXTURE);
		glPopMatrix();

		glMatrixMode(GL_PROJECTION);
		glPopMatrix();

		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();

		glEnable(GL_DEPTH_TEST);
	}

	void CMundoServidor::OnDraw()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glMatrixMode(GL_MODELVIEW);	
		glLoadIdentity();
		
		gluLookAt(0.0, 0, 17,
			0.0, 0.0, 0.0,
			0.0, 1.0, 0.0);

		char cad[100];
		pthread_mutex_lock(&mutex_conexiones);
		std::string nombre1 = (nombres.size() > 0) ? nombres[0] : "Jugador1";
		std::string nombre2 = (nombres.size() > 1) ? nombres[1] : "Jugador2";
		pthread_mutex_unlock(&mutex_conexiones);

		sprintf(cad, "%s: %d", nombre1.c_str(), puntos1);
		print(cad, 10, 0, 1, 1, 1);
		sprintf(cad, "%s: %d", nombre2.c_str(), puntos2);
		print(cad, 650, 0, 1, 1, 1);

		for (size_t i = 0; i < paredes.size(); i++)
			paredes[i].Dibuja();

		fondo_izq.Dibuja();
		fondo_dcho.Dibuja();
		jugador1.Dibuja();
		jugador2.Dibuja();
		esfera.Dibuja();

		glutSwapBuffers();
	}

	void CMundoServidor::OnTimer(int value)
	{	
		jugador1.Mueve(0.025f);
		jugador2.Mueve(0.025f);
		esfera.Mueve(0.025f);

		for (size_t i = 0; i < paredes.size(); i++)
		{
			paredes[i].Rebota(esfera);
			paredes[i].Rebota(jugador1);
			paredes[i].Rebota(jugador2);
		}

		jugador1.Rebota(esfera);
		jugador2.Rebota(esfera);
		
		if (fondo_izq.Rebota(esfera))
		{
			esfera.centro.x = 0;
			esfera.centro.y = rand() / (float)RAND_MAX;
			esfera.velocidad.x = 2 + 2 * rand() / (float)RAND_MAX;
			esfera.velocidad.y = 2 + 2 * rand() / (float)RAND_MAX;
			puntos2++;

			char mensaje[100];
			sprintf(mensaje, "Jugador 2 marca 1 punto, lleva un total de %d puntos\n", puntos2);
			write(fd_pipe, mensaje, strlen(mensaje) + 1);
		}

		if (fondo_dcho.Rebota(esfera))
		{
			esfera.centro.x = 0;
			esfera.centro.y = rand() / (float)RAND_MAX;
			esfera.velocidad.x = -2 - 2 * rand() / (float)RAND_MAX;
			esfera.velocidad.y = -2 - 2 * rand() / (float)RAND_MAX;
			puntos1++;

			char mensaje[100];
			sprintf(mensaje, "Jugador 1 marca 1 punto, lleva un total de %d puntos\n", puntos1);
			write(fd_pipe, mensaje, strlen(mensaje) + 1);
		}
		
		if (puntos1 >= 3 || puntos2 >= 3)
		{
			exit(0);
		}
		
		char cad[200];
		sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d\n", 
			esfera.centro.x, esfera.centro.y, 
			jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2, 
			jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2, 
			puntos1, puntos2);

		// Envío por tubería a logger y bot
		write(fd_pipe, cad, strlen(cad) + 1);

		// Envío por socket a TODOS los clientes conectados
		pthread_mutex_lock(&mutex_conexiones);
		for (size_t i = 0; i < conexiones.size(); i++) {
			conexiones[i].Send(cad, sizeof(cad));
		}
		pthread_mutex_unlock(&mutex_conexiones);
		
		glutPostRedisplay();
	}

	void CMundoServidor::OnKeyboardDown(unsigned char key, int x, int y)
	{
		switch (key)
		{
		case 's': jugador1.velocidad.y = -4; break;
		case 'w': jugador1.velocidad.y = 4; break;
		case 'l': jugador2.velocidad.y = -4; break;
		case 'o': jugador2.velocidad.y = 4; break;
		}
	}

	void* hilo_conexiones(void* d)
	{
		CMundoServidor* p = (CMundoServidor*)d;
		p->GestionaConexiones();
		return NULL;
	}

	void* hilo_comandos(void* d)
	{
		DatosCliente* datos = (DatosCliente*)d;
		CMundoServidor* p = datos->mundo;
		int indice = datos->indice;
		delete datos;
		p->RecibeComandosJugador(indice);
		return NULL;
	}

	void* hilo_bot(void* d)
	{
		CMundoServidor* p = (CMundoServidor*)d;
		p->RecibeComandosBot();
		return NULL;
	}

	void CMundoServidor::GestionaConexiones()
	{
		while (1) {
			Socket nuevo_cliente = servidor.Accept();
			char nombre_cliente[50];
			if (nuevo_cliente.Receive(nombre_cliente, sizeof(nombre_cliente)) > 0) {
				pthread_mutex_lock(&mutex_conexiones);
				conexiones.push_back(nuevo_cliente);
				nombres.push_back(std::string(nombre_cliente));
				int indice = (int)conexiones.size() - 1;
				pthread_mutex_unlock(&mutex_conexiones);

				std::cout << "Cliente [" << indice << "] conectado: " << nombre_cliente << std::endl;

				DatosCliente* datos = new DatosCliente;
				datos->mundo = this;
				datos->indice = indice;

				pthread_t thid_cliente;
				pthread_create(&thid_cliente, NULL, hilo_comandos, datos);
				pthread_detach(thid_cliente);
			}
		}
	}

	void CMundoServidor::RecibeComandosJugador(int indice)
	{
		while (1) {
			char cad[10];
			pthread_mutex_lock(&mutex_conexiones);
			Socket sock_cliente = conexiones[indice];
			pthread_mutex_unlock(&mutex_conexiones);

			int bytes = sock_cliente.Receive(cad, sizeof(cad));
			if (bytes <= 0) {
				std::cout << "Cliente [" << indice << "] desconectado." << std::endl;
				break;
			}

			unsigned char key = cad[0];
			if (indice == 0) {
				// El primer cliente controla la raqueta izquierda (jugador1)
				if (key == 's') jugador1.velocidad.y = -4;
				if (key == 'w') jugador1.velocidad.y = 4;
				if (key == 'p') jugador1.velocidad.y = 0;
			} else if (indice == 1) {
				// El segundo cliente controla la raqueta derecha (jugador2) con w/s o o/l
				if (key == 's' || key == 'l') jugador2.velocidad.y = -4;
				if (key == 'w' || key == 'o') jugador2.velocidad.y = 4;
				if (key == 'p') jugador2.velocidad.y = 0;
			}
		}
	}

	void CMundoServidor::RecibeComandosBot()
	{
		while (1) {
			usleep(10);
			char cad[100];
			int n = read(fd_pipe_in, cad, sizeof(cad));
			if (n > 0) {
				unsigned char key;
				sscanf(cad, "%c", &key);
				if (key == 's') jugador1.velocidad.y = -4;
				if (key == 'w') jugador1.velocidad.y = 4;
				if (key == 'p') jugador1.velocidad.y = 0;
				if (key == 'l') jugador2.velocidad.y = -4;
				if (key == 'o') jugador2.velocidad.y = 4;
			}
		}
	}

	void CMundoServidor::Init()
	{
		puntos1 = 0;
		puntos2 = 0;
		pthread_mutex_init(&mutex_conexiones, NULL);

		Plano p;
		// pared inferior
		p.x1 = -7; p.y1 = -5;
		p.x2 = 7;  p.y2 = -5;
		paredes.push_back(p);

		// superior
		p.x1 = -7; p.y1 = 5;
		p.x2 = 7;  p.y2 = 5;
		paredes.push_back(p);

		fondo_izq.r = 0;
		fondo_izq.x1 = -7; fondo_izq.y1 = -5;
		fondo_izq.x2 = -7; fondo_izq.y2 = 5;

		fondo_dcho.r = 0;
		fondo_dcho.x1 = 7; fondo_dcho.y1 = -5;
		fondo_dcho.x2 = 7; fondo_dcho.y2 = 5;

		// a la izq
		jugador1.g = 0;
		jugador1.x1 = -6; jugador1.y1 = -1;
		jugador1.x2 = -6; jugador1.y2 = 1;

		// a la dcha
		jugador2.g = 0;
		jugador2.x1 = 6; jugador2.y1 = -1;
		jugador2.x2 = 6; jugador2.y2 = 1;

		// Tuberías para logger y bot
		mkfifo("pipe_coor", 0666);
		fd_pipe = open("pipe_coor", O_RDWR);
		if (fd_pipe < 0) {
			perror("Error al abrir la tuberia de coordenadas en el servidor");
		}
		
		mkfifo("pipe_teclas", 0666);
		fd_pipe_in = open("pipe_teclas", O_RDWR); 
		if (fd_pipe_in < 0) {
			perror("No se pudo abrir la tuberia de teclas en el servidor");
		}

		// Inicializar socket del servidor
		char ip[] = "127.0.0.1";
		if (servidor.InitServer(ip, 8000) < 0) {
			perror("Error al iniciar servidor de sockets");
			exit(1);
		}

		// Hilo para aceptar múltiples conexiones de clientes concurrentemente
		pthread_create(&thid_conexiones, NULL, hilo_conexiones, this);

		// Hilo para comandos del bot
		pthread_create(&thid_bot, NULL, hilo_bot, this);
		
	
}

