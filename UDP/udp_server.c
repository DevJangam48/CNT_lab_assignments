#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t len = sizeof(client_addr);

    // 1. Create a UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("UDP Server Socket Created\n");

    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    // 2. Bind the socket to an IP address and port
    server_addr.sin_family = AF_INET; 
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket Bound to Port %d\n", PORT);

    printf("Waiting to receive message...\n");
    // 3. Receive a message from a client
    // This is a blocking call
    int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, 0,
                     (struct sockaddr *) &client_addr, &len);

    buffer[n] = '\0'; // Null-terminate the received string
    printf("Message from client: %s\n", buffer);

    // 4. Send a reply back to the client
    const char *reply_message = "Hello from server";
    sendto(sockfd, reply_message, strlen(reply_message), 0,
           (const struct sockaddr *) &client_addr, len);
    printf("Reply sent to client.\n");

    close(sockfd);
    printf("Socket Closed\n");
    return 0;
}