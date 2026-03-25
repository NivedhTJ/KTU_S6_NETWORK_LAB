#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 256

void reverse(char *str)
{
    int i = 0, j = strlen(str) - 1;
    if (str[j] == '\n')
    {
        j--;
    }
    while (i < j)
    {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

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

    bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address));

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

        reverse(buffer);
        printf("Server:%s\n", buffer);

        sendto(
            sockfd,
            buffer,
            strlen(buffer),
            0,
            (struct sockaddr *)&client_address,
            &addr_size);

        if (strncmp(buffer, "quit", 4) == 0)
        {
            printf("Server disconnected.\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}