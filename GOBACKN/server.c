#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>

int main()
{
    int sockfd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);
    int PORT;
    int expected_seq = 0;
    int received_seq, received_data;
    int max_frames;
    int recv_frames = 0;

    printf("Enter port address: ");
    scanf("%d", &PORT);
    printf("Enter num of frames to receive: ");
    scanf("%d", &max_frames);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));
    srand(time(NULL));

    printf("Server listening...\n\n");

    while (max_frames >= recv_frames)
    {

        if (recv_frames == max_frames)
        {
            break;
        }
        // Receive Sequence and Data
        recvfrom(sockfd, &received_seq, sizeof(int), 0, (struct sockaddr *)&client, &len);
        recvfrom(sockfd, &received_data, sizeof(int), 0, (struct sockaddr *)&client, &len);

        // Simulate random packet loss one out of 3
        if (rand() % 3 == 0)
        {
            printf("Dropped Frame %d (Simulated Loss)\n", received_seq);
            continue;
        }

        if (received_seq == expected_seq)
        {
            printf("Received Frame %d: Data %d. Sending ACK.\n\n", received_seq, received_data);
            sendto(sockfd, &received_seq, sizeof(int), 0, (struct sockaddr *)&client, len);
            expected_seq++;
            recv_frames++;
        }
        else
        {
            printf("Out-of-order Frame %d discarded (Expected %d)\n", received_seq, expected_seq);
        }
        sleep(2);
    }

    printf("Server received all frames\n");

    close(sockfd);
    return 0;
}