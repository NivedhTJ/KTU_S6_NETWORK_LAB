#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 256

int main()
{
    char BUFFER[BUFFER_SIZE];
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    int PORT;
    printf("Enter port address: ");
    scanf("%d", &PORT);
    getchar();
    struct sockaddr_in server_address, client_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address));
    listen(sockfd, 5);

    socklen_t addr_size = sizeof(client_address);
    int newsockfd = accept(sockfd, (struct sockaddr *)&client_address, &addr_size);

    while (1)
    {
        int bytes = recv(newsockfd, BUFFER, BUFFER_SIZE, 0);
        if (bytes <= 0)
        {
            printf("Client disconnected.\n");
            break;
        }

        BUFFER[bytes] = '\0';

        if (strncmp(BUFFER, "quit", 4) == 0)
        {
            printf("Client terminated connection.\n");
            break;
        }

        printf("Client: %s", BUFFER);

        int i = 0, j = strlen(BUFFER) - 1;
        if (BUFFER[j] == '\n')
            j--;

        int flag = 1;
        while (i < j)
        {
            if (BUFFER[i] != BUFFER[j])
            {
                flag = 0;
                break;
            }
            i++;
            j--;
        }

        if (flag)
            strcpy(BUFFER, "Palindrome\n");
        else
            strcpy(BUFFER, "Not Palindrome\n");
        printf("Server:%s", BUFFER);

        send(newsockfd, BUFFER, strlen(BUFFER), 0);

        if (strncmp(BUFFER, "quit", 4) == 0)
        {
            printf("Server disconnected.\n");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}