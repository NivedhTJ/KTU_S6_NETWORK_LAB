#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_FRAMES 100

int main() {
    int sockfd, PORT, total_frames, wsize;
    int base = 0, next_seq = 0;
    int payloads[MAX_FRAMES];
    int acked[MAX_FRAMES] = {0}; // Track individual ACKs
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    printf("Enter port: "); scanf("%d", &PORT);
    printf("Number of frames: "); scanf("%d", &total_frames);
    printf("Window size: "); scanf("%d", &wsize);

    for (int i = 0; i < total_frames; i++) {
        printf("Data for Frame %d: ", i);
        scanf("%d", &payloads[i]);
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    struct timeval timeout = {0, 500000};
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    printf("\n--- Selective Repeat Transmission Started ---\n");

    while (base < total_frames) {
        while (next_seq < base + wsize && next_seq < total_frames) {
            printf("Sending Frame %d: %d\n", next_seq, payloads[next_seq]);
            sendto(sockfd, &next_seq, sizeof(int), 0, (struct sockaddr*)&server, len);
            sendto(sockfd, &payloads[next_seq], sizeof(int), 0, (struct sockaddr*)&server, len);
            next_seq++;
        }

        int ack;
        if (recvfrom(sockfd, &ack, sizeof(int), 0, (struct sockaddr*)&server, &len) > 0) {
            printf("Received ACK for Frame %d\n", ack);
            acked[ack] = 1; // Mark this specific frame as received

            // Slide window only if the base frame is ACKed
            while (acked[base] && base < total_frames) {
                base++;
                printf("Window Slid to %d \n", base);
            }
        } else {
            printf("Timeout! Retransmitting ONLY Frame %d\n", base);
            sendto(sockfd, &base, sizeof(int), 0, (struct sockaddr*)&server, len);
            sendto(sockfd, &payloads[base], sizeof(int), 0, (struct sockaddr*)&server, len);
        }
        sleep(5);
    }

    printf("\nSuccess: All frames delivered via Selective Repeat.\n");
    close(sockfd);
    return 0;
}
