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
    char expression[BUFFER_SIZE];

    // 1. Create and configure UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // 2. Get expression from user
    printf("Enter an expression: ");
    fgets(expression, BUFFER_SIZE, stdin);
    expression[strcspn(expression, "\n")] = 0; // Remove trailing newline

    // 3. Send the expression to the server
    sendto(sockfd, expression, strlen(expression), 0,
           (const struct sockaddr *) &server_addr, sizeof(server_addr));
    printf("Sent expression to server.\n");

    // 4. Receive the result from the server
    socklen_t len = sizeof(server_addr);
    int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, 0,
                     (struct sockaddr *) &server_addr, &len);
    buffer[n] = '\0';
    printf("Answer from server: %s\n", buffer);

    // 5. Close the socket
    close(sockfd);
    return 0;
}