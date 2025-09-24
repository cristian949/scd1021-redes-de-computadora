/*
 * Cliente TCP que se conecta a un servidor y envía mensajes desde la entrada estándar.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    /* Crear socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error al crear el socket");
        return EXIT_FAILURE;
    }

    /* Configurar dirección del servidor */
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Dirección inválida o no soportada\n");
        close(sockfd);
        return EXIT_FAILURE;
    }

    /* Conectar al servidor */
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error en connect");
        close(sockfd);
        return EXIT_FAILURE;
    }
    printf("Conectado al servidor. Escribe mensajes (Ctrl+D para salir):\n");

    /* Leer de stdin y enviar al servidor */
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t len = strlen(buffer);
        if (send(sockfd, buffer, len, 0) < 0) {
            perror("Error al enviar datos");
            break;
        }
        ssize_t bytes = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Eco del servidor: %s", buffer);
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}