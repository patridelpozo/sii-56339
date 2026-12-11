# Juego de tenis, laboratorio de Sistemas Informáticos Industriales
Alumna: Patricia del Pozo Maldonado
Matrícula: 56339


# Práctica 1
# Fecha 02/10/2026

# Descripción
Modificación del código para añadir movimiento a la esfera y a las raquetas.

# Código modificado
Cambios en "void Esfera::Mueve(float t)" y en "void Raqueta::Mueve(float t)".

# Controles
Movimiento de las raquetas con las teclas O-L (raqueta derecha, jugador 2) y W-S (raqueta izquierda, jugador 1), siendo la primera tecla el control de subir y la segunda el de bajar, respectivamente. 

 
# Práctica 2
# Fecha 02/10/2026

# Descripción
Modificación del código para añadir un fifo que conecte logger con tenis. Además, se añade la condición de que, cuando un jugador llegue a 3 puntos, se acabe la partida.

# Código modificado
Se añade en la carpeta src logger.cpp con su respectivo código.
Cambios en Mundo.cpp.


# Práctica 3
# Fecha 30/10/2026

# Descripción
Modificación del código para añadir bot que juege al juego del tenis. De esta forma el jugador 1 (izquierda) es la máquina y el jugador 2 (derecha) es el usuario.

# Código modificado
Se añade en la carpeta src bot.cpp con su respectivo código.
Cambios en Mundo.cpp. 
Para ejecutarlo se abren dos terminales: primero en una de ellas se ejecuta ./tenis, después en la otra se ejecuta ./bot datos_tenis.bin


# Práctica 4
# Fecha 27/11/2026

# Descripción
Modificación del código para transformar el juego en una arquitectura cliente-servidor mediante tuberías (FIFOs). Se comunican cuatro procesos independientes (Servidor, Cliente, Logger y Bot), pasando las coordenadas y los puntos a través de pipe_ coor, y recibiendo los comandos de las raquetas mediante pipe_teclas gracias a un hilo concurrente en el servidor.

# Código modificado
Se eliminan tenis.cpp, Mundo.cpp y Mundo.h. Se copian estos y se renombran como MundoServidor.h, MundoServidor.cpp, MundoCliente.h, MundoCliente.cpp, servidor.cpp y cliente.cpp. 
Se modifica el código de cada uno para adaptarlo a la nueva estructura, usando el código que se tenía hecho de base. Se añaden dos tuberías: pipe_teclas y pipe_coor, además de la incorporación de bot.cpp adaptado a los FIFOs.


# Práctica 5
# Fecha 11/12/2026

# Descripción
Modificación del código para sustituir la comunicación por tuberías entre el servidor y los clientes por sockets TCP/IP, manteniendo los FIFOs (pipe_coor y pipe_teclas) únicamente para logger y bot. Se implementa tanto la versión básica como la concurrente para múltiples clientes: el cliente solicita el nombre del jugador por consola y lo envía al servidor, mientras que el servidor acepta conexiones en bucle mediante un hilo y crea un hilo independiente por cada cliente para recibir sus teclas, sincronizando el acceso a los sockets y nombres con un mutex y difundiendo las coordenadas en OnTimer.

# Código modificado
Se añaden Socket.h (en include/) y Socket.cpp (en src/), y se actualiza CMakeLists.txt para enlazar Socket.cpp en servidor y cliente. Se modifican MundoCliente.h y MundoCliente.cpp (Init, OnTimer y OnKeyboardDown) para conectar por socket, enviar nombre/teclas y recibir coordenadas, y MundoServidor.h y MundoServidor.cpp (Init, GestionaConexiones, RecibeComandosJugador, OnTimer y OnDraw) para gestionar múltiples clientes de forma concurrente.

