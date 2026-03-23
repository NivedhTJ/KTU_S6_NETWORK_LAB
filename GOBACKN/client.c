#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/time.h>

int main()
{
    int sockfd;
    struct sockaddr_in server;
    socklen_t len = sizeof(server);
    int PORT, frames, wsize;
    int base = 0, next_seq = 0;
    int frame_payloads[100];

    printf("Enter port address: ");
    scanf("%d", &PORT);
    printf("Enter number of frames: ");
    scanf("%d", &frames);
    printf("Enter window size: ");
    scanf("%d", &wsize);

    for (int i = 0; i < frames; i++)
    {
        printf("Data for Frame %d: ", i);
        scanf("%d", &frame_payloads[i]);
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Set a 2-second timeout for receiving ACKs
    struct timeval timeout;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    printf("\n--- Starting Go-Back-N Transmission ---\n");

    while (base < frames)
    {
        // 1. Send frames within the window
        while (next_seq < base + wsize && next_seq < frames)
        {
            printf("Sending Frame %d [Data: %d]\n", next_seq, frame_payloads[next_seq]);

            // Send Sequence Number then Data
            sendto(sockfd, &next_seq, sizeof(int), 0, (struct sockaddr *)&server, len);
            sendto(sockfd, &frame_payloads[next_seq], sizeof(int), 0, (struct sockaddr *)&server, len);
            next_seq++;
        }

        // 2. Wait for ACK
        int ack_received;
        if (recvfrom(sockfd, &ack_received, sizeof(int), 0, (struct sockaddr *)&server, &len) > 0)
        {
            printf("Received ACK for Frame %d\n", ack_received);
            // Sliding the window: base moves to the next frame after the ACKed one
            if (ack_received >= base)
            {
                base = ack_received + 1;
            }
        }
        else
        {
            // 3. Timeout: Go Back to Base
            printf("\nTimeout .Retransmitting from Frame %d\n\n", base);
            next_seq = base;
        }
        sleep(2);
    }

    printf("\nAll frames delivered. Closing connection.\n");
    close(sockfd);
    return 0;
}
