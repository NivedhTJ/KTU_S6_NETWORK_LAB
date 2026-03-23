#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(){
    int port;
    printf("Enter port address: ");
    scanf("%d", &port);
    int sock = 0;
    struct sockaddr_in serv_addr;
    char filename[BUFFER_SIZE];
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return -1;
    }

    printf("Enter the file name to request: ");
    scanf("%s", filename);
    send(sock, filename, strlen(filename), 0);

    // Generate unique filename
    char target_name[BUFFER_SIZE + 20];
    sprintf(target_name, "received_%s", filename);
    
    int counter = 1;
    char temp_name[BUFFER_SIZE + 30];
    strcpy(temp_name, target_name);

    // Check if file exists; if so, rename to received_filename(1).txt etc.
    while (access(temp_name, F_OK) == 0) {
        sprintf(temp_name, "received_%d_%s", counter++, filename);
    }

    FILE *fp = fopen(temp_name, "wb");
    int bytes_received;
    int total_bytes = 0;

    while ((bytes_received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        if (strcmp(buffer, "NOT_FOUND") == 0) {
            printf("Error: File not found on server.\n");
            fclose(fp);
            remove(temp_name);
            return 1;
        }
        fwrite(buffer, 1, bytes_received, fp);
        total_bytes += bytes_received;
    }

    if (total_bytes > 0) {
        printf("File saved as: %s\n", temp_name);
    }
    
    fclose(fp);
    close(sock);
    return 0;
}