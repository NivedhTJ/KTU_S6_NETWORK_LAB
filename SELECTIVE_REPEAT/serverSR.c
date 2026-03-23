#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>

int main() {
    int sockfd, PORT, max_frames;
    int expected_seq = 0, recv_count = 0;
    int received[100] = {0};
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    printf("Enter port: "); scanf("%d", &PORT);
    printf("Total frames to expect: "); scanf("%d", &max_frames);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));
    srand(time(NULL));

    printf("SR Server Listening...\n\n");

    while (expected_seq < max_frames) {
        int seq, data;
        recvfrom(sockfd, &seq, sizeof(int), 0, (struct sockaddr*)&client, &len);
        recvfrom(sockfd, &data, sizeof(int), 0, (struct sockaddr*)&client, &len);

        if (rand() % 3 == 0) {
            printf("Dropped Frame %d (Simulated Loss)\n", seq);
            continue;
        }

        printf("Received Frame %d: Data %d\n", seq, data);
        
        // Send ACK for the specific frame received
        sendto(sockfd, &seq, sizeof(int), 0, (struct sockaddr*)&client, len);
        printf("Sent ACK %d\n", seq);

        // Mark as received and buffer it
        if (seq >= expected_seq) {
            received[seq] = 1;
        }

        while (received[expected_seq] && expected_seq < max_frames) {
            printf("Frame %d delivered to app\n", expected_seq);
            expected_seq++;
        }
        sleep(5);
    }
    
    printf("\nServer received all frames successfully.\n");
    close(sockfd);
    return 0;
}
