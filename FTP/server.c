#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int port;
    printf("Enter port: ");
    scanf("%d", &port);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 1);

    printf("Waiting for client...\n");

    int client_socket = accept(server_fd, NULL, NULL);

    char filename[BUFFER_SIZE];
    read(client_socket, filename, BUFFER_SIZE);

    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        send(client_socket, "NOT_FOUND", 9, 0);
    } else {
        char buffer[BUFFER_SIZE];
        int n;

        while ((n = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
            send(client_socket, buffer, n, 0);
        }

        fclose(fp);
    }

    close(client_socket);
    close(server_fd);
    return 0;
}
