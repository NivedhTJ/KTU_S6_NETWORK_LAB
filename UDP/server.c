#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 256

int main()
{
    char buffer[BUFFER_SIZE];
    int sockfd;
    int PORT;

    struct sockaddr_in server_address, client_address;
    socklen_t addr_size = sizeof(client_address);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Enter port number: ");
    scanf("%d", &PORT);
    getchar();

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Bind failed");
        close(sockfd);
        exit(1);
    }

    printf("UDP Server started...\n");

    while (1)
    {
        int bytes = recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE - 1,
            0,
            (struct sockaddr *)&client_address,
            &addr_size);

        if (bytes < 0)
        {
            perror("recvfrom failed");
            break;
        }

        buffer[bytes] = '\0';
        printf("Client: %s", buffer);

        if (strncmp(buffer, "quit", 4) == 0)
        {
            printf("Client disconnected. Server waiting for new client connection....\n");
            break;
        }

        printf("Server: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        sendto(
            sockfd,
            buffer,
            strlen(buffer),
            0,
            (struct sockaddr *)&client_address,
            addr_size);

        if (strncmp(buffer, "quit", 4) == 0)
        {
            printf("Server disconnected.\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}