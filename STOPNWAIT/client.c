#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
int main()
{
    int sockfd;
    struct sockaddr_in server;
    char resp, rdata;
    char type = 'd';
    int data = 999;
    int PORT, frames;
    printf("Enter port address: ");
    scanf("%d", &PORT);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    connect(sockfd, (struct sockaddr *)&server, sizeof(server));

    while (1)
    {
        printf("Enter data to be sent: ");
        scanf("%d", &data);
        if (data == 0)
        {
            printf("Client has exited\n");
            write(sockfd, &type, 1);
            write(sockfd, &data, 1);
            break;
        }
        printf("Sending Frame %d\n", data);
        write(sockfd, &type, 1);
        write(sockfd, &data, 1);
        if (read(sockfd, &resp, 1) <= 0)
            break;
        if (read(sockfd, &rdata, 1) <= 0)
            break;
        if (resp == 'a')
        {
            printf("ACK Received for %d\n\n", rdata);
        }
    }
    close(sockfd);
    return 0;
}