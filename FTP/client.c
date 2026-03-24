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

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    char filename[BUFFER_SIZE];
    printf("Enter filename: ");
    scanf("%s", filename);

    send(sock, filename, strlen(filename), 0);

    char save_name[BUFFER_SIZE + 20];
    sprintf(save_name, "received_%s", filename);

    int count = 1;
    while (access(save_name, F_OK) == 0) {
        sprintf(save_name, "received_%d_%s", count++, filename);
    }

    FILE *fp = fopen(save_name, "wb");

    char buffer[BUFFER_SIZE];
    int n;

    while ((n = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        if (strcmp(buffer, "NOT_FOUND") == 0) {
            printf("File not found on server\n");
            fclose(fp);
            remove(save_name);
            return 1;
        }
        fwrite(buffer, 1, n, fp);
    }

    printf("File saved as: %s\n", save_name);

    fclose(fp);
    close(sock);
    return 0;
}