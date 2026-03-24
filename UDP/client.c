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

    struct sockaddr_in server_address;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Enter server port number: ");
    scanf("%d", &PORT);
    getchar();

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    printf("UDP Client started...\n");

    while (1)
    {
        printf("\nClient: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        sendto(
            sockfd,
            buffer,
            strlen(buffer),
            0,
            (struct sockaddr *)&server_address,
            sizeof(server_address));

        if (strncmp(buffer, "quit", 4) == 0)
        {
            printf("Client disconnected.\n");
            break;
        }

        int bytes = recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE - 1,
            0,
            NULL,
            NULL);

        if (bytes < 0)
        {
            perror("recvfrom failed");
            break;
        }

        buffer[bytes] = '\0';
        printf("Server: %s", buffer);

        if (strncmp(buffer, "quit", 4) == 0)
        {
            printf("Server disconnected. Client also has disconnected\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}