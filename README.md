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

