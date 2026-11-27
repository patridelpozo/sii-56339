#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "DatosMemCompartida.h" // Tus estructuras base de la P3
#include <sys/types.h>
#include <sys/stat.h>
#include <cstring>

int main(int argc, char* argv[])
{
    int fd_teclas, fd_coor;
    
    // Abrir la tubería de teclas (pipe_teclas) en modo escritura
    fd_teclas = open("pipe_teclas", O_WRONLY);
    if (fd_teclas == -1) {
        perror("Error al abrir pipe_teclas en el bot"); 
        return 1;
    }

    // Abrir la tubería de coordenadas (pipe_coor) para leer dónde está la pelota
    fd_coor = open("pipe_coor", O_RDONLY);
    if (fd_coor == -1) {
        perror("Error al abrir pipe_coor en el bot"); 
        close(fd_teclas);
        return 1;
    }
    
    printf("Bot conectado correctamente.\n");

    DatosMemCompartida dat;
    char buffer[1024];

    while(1)
    {
        usleep(25000); // Pausa para sincronizar con el bucle del servidor

        // Leemos las coordenadas que emite el servidor por pipe_coor
        int n = read(fd_coor, buffer, sizeof(buffer) - 1);
        if (n > 0) {
            buffer[n] = '\0';
            
            if (strstr(buffer, "marca") != NULL) {
                continue; // Si el servidor manda el texto de gol, lo ignoramos
            }
            
            // Tomamos la última línea recibida para evitar coordenadas atrasadas
            char *ultima_linea = buffer;
            char *ptr = buffer;
            while ((ptr = strchr(ptr, '\n')) != NULL) {
                if (*(ptr + 1) != '\0') {
                    ultima_linea = ptr + 1;
                }
                ptr++;
            }
            
            float j2_x1_dummy, j2_y1_dummy, j2_x2_dummy, j2_y2_dummy;
            int p1_dummy, p2_dummy; // Variables temporales para los puntos
            
            sscanf(ultima_linea, "%f %f %f %f %f %f %f %f %f %f %d %d", 
                   &dat.esfera.centro.x, &dat.esfera.centro.y, 
                   &dat.jugador1.x1, &dat.jugador1.y1, &dat.jugador1.x2, &dat.jugador1.y2, 
                   &j2_x1_dummy, &j2_y1_dummy, &j2_x2_dummy, &j2_y2_dummy, 
                   &p1_dummy, &p2_dummy); // <--- Usamos variables temporales en lugar de dat.puntos1/2
        }

        // LÓGICA DE LA PRÁCTICA 3
        float centro_raqueta1 = (dat.jugador1.y1 + dat.jugador1.y2) / 2.0f;
        float margen = 0.15f;

        if (dat.esfera.centro.y > centro_raqueta1 + margen) {
            dat.accion = 1; // Subir (jugador 1 -> 'w')
        }
        else if (dat.esfera.centro.y < centro_raqueta1 - margen) {
            dat.accion = -1; // Bajar (jugador 1 -> 's')
        }
        else {
            dat.accion = 0;
        }
        
        // ENVÍO DE LA TECLA POR EL FIFO
        char cadena_tecla[10];
       if (dat.accion == 1) {
            sprintf(cadena_tecla, "w");
            write(fd_teclas, cadena_tecla, strlen(cadena_tecla) + 1);
        }
        else if (dat.accion == -1) {
            sprintf(cadena_tecla, "s");
            write(fd_teclas, cadena_tecla, strlen(cadena_tecla) + 1);
        }
        else {
            sprintf(cadena_tecla, "p");
            write(fd_teclas, cadena_tecla, strlen(cadena_tecla) + 1);
        }
    }
    
    close(fd_teclas);
    close(fd_coor);
    return 0;
}
