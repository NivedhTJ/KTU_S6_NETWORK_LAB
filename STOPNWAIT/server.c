#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
int main()
{
    int sockfd, newfd;
    struct sockaddr_in server, client;
    char type;
    int PORT, data;
    printf("Enter port address: ");
    scanf("%d", &PORT);

    socklen_t len = sizeof(client);
    char ack = 'a', cor = 'c';
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));
    listen(sockfd, 5);

    printf("Stop-and-Wait Server Waiting...\n");
    newfd = accept(sockfd, (struct sockaddr *)&client, &len);

    while (1)
    {

        if (read(newfd, &type, 1) <= 0)
            break;

        if (read(newfd, &data, 1) <= 0)
            break;

        if (data == 0)
        {
            printf("\nClient has exited. Closing server...\n");
            break;
        }

        if (type == 'd')
        {
            printf("Frame %d Received\n", data);
            write(newfd, &ack, 1);
            write(newfd, &data, 1);
        }
    }
    close(newfd);
    close(sockfd);
    return 0;
}