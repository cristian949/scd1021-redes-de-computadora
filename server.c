/*
 * Servidor TCP concurrente en C.
 *
 * Este programa crea un socket TCP, se enlaza a un puerto específico y
 * escucha conexiones entrantes.  Por simplicidad, maneja una conexión
 * a la vez y hace eco de los mensajes recibidos.  Para una versión
 * concurrente se podría crear un hilo por cliente usando pthreads.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    /* Crear socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error al crear el socket");
        return EXIT_FAILURE;
    }

    /* Configurar dirección */
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    /* Enlazar */
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error en bind");
        close(server_fd);
        return EXIT_FAILURE;
    }

    /* Escuchar */
    if (listen(server_fd, 5) < 0) {
        perror("Error en listen");
        close(server_fd);
        return EXIT_FAILURE;
    }
    printf("Servidor escuchando en el puerto %d\n", PORT);

    /* Aceptar una conexión */
    client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if (client_fd < 0) {
        perror("Error en accept");
        close(server_fd);
        return EXIT_FAILURE;
    }
    printf("Cliente conectado\n");

    /* Bucle de recepción y eco */
    ssize_t bytes;
    while ((bytes = read(client_fd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[bytes] = '\0';
        printf("Mensaje recibido: %s", buffer);
        send(client_fd, buffer, bytes, 0);
    }

    printf("Cliente desconectado\n");
    close(client_fd);
    close(server_fd);
    return EXIT_SUCCESS;
}