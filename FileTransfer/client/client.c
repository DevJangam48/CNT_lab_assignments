// client_send.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

void send_file(FILE *fp, int sockfd) {
    char data[BUFFER_SIZE] = {0};
    size_t n;

    while ((n = fread(data, 1, BUFFER_SIZE, fp)) > 0) {
        if (send(sockfd, data, n, 0) == -1) {
            perror("Error in sending file.");
            exit(1);
        }
    }
}

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    FILE *fp;

    // 1. Create and configure client socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    // 2. Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
    printf("Connected to Server.\n");

    // 3. Open the file to be sent
    fp = fopen("message.txt", "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // 4. Send the file
    printf("Sending file...\n");
    send_file(fp, sock);
    printf("File sent successfully.\n");

    // 5. Close resources
    fclose(fp);
    close(sock);
    printf("Connection closed.\n");

    return 0;
}