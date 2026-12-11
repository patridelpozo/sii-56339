// MundoServidor.h: interface for the CMundoServidor class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
#define AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

#include <vector>
#include "Plano.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Esfera.h"
#include "Raqueta.h"
#include "Socket.h"

class CMundoServidor  
{
public:
	//PARA LA VERSIÓN CLIENTE BÁSICO P5
	/*void Init();
	CMundoServidor();
	virtual ~CMundoServidor();
		
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();	

	void EsperaConexion();
	void RecibeComandosJugador();
	void RecibeComandosBot();
	
	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
	int fd_pipe;
	int fd_pipe_in;
	
	Socket servidor; // Socket de escucha/conexión
	Socket conexion; // Socket de comunicación con el cliente
	bool cliente_conectado;
	
	pthread_t thid_conexion;
	pthread_t thid_comandos;
	pthread_t thid_bot;*/
	
	
	//PARA LA VERSIÓN CLIENTE MÚLTIPLE P5
	void Init();
	CMundoServidor();
	virtual ~CMundoServidor();
	
	void InitGL();	
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();	

	void GestionaConexiones();
	void RecibeComandosJugador(int indice);
	void RecibeComandosBot();
	
	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
	int fd_pipe;
	int fd_pipe_in;
	
	Socket servidor;
	std::vector<Socket> conexiones;
	std::vector<std::string> nombres;
	
	pthread_mutex_t mutex_conexiones;
	pthread_t thid_conexiones;
	pthread_t thid_bot;
	

	

	
};

#endif // !defined(AFX_MUNDOSERVIDOR_H__INCLUDED_)
