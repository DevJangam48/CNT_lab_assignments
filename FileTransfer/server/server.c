// server_recv.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void write_file(int sockfd) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int n;

    // Open a new file in write-binary mode
    fp = fopen("received_file.txt", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    // Read data from the socket and write to the file
    while ((n = read(sockfd, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, n, fp);
    }

    if (n < 0) {
        perror("Read error");
    }

    fclose(fp);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // 1. Create and configure the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 2. Bind and listen
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);
    printf("Server listening on port %d...\n", PORT);

    // 3. Accept a connection
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    printf("Connection accepted from client.\n");

    // 4. Receive the file
    printf("Receiving file...\n");
    write_file(new_socket);
    printf("File received successfully. Saved as 'received_file.txt'.\n");

    // 5. Close sockets
    close(new_socket);
    close(server_fd);
    printf("Connection closed.\n");

    return 0;
}