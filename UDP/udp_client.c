#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    const char *message = "Hello from client";

    // 1. Create a UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("UDP Client Socket Created\n");

    memset(&server_addr, 0, sizeof(server_addr));

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // 2. Send a message to the server
    sendto(sockfd, message, strlen(message), 0,
           (const struct sockaddr *) &server_addr, sizeof(server_addr));
    printf("Message sent to server.\n");

    // 3. Receive the server's reply
    socklen_t len = sizeof(server_addr);
    int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, 0,
                     (struct sockaddr *) &server_addr, &len);

    buffer[n] = '\0'; 
    printf("Reply from server: %s\n", buffer);

    close(sockfd);
    printf("Socket Closed\n");

    return 0;
}