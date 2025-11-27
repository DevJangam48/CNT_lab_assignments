#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <math.h> 

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define PORT 8080
#define BUFFER_SIZE 1024

double calculate(char* expression) {
    double angle_deg, angle_rad;
    char result_str[BUFFER_SIZE];

    if (strncmp(expression, "sin", 3) == 0 && sscanf(expression, "sin(%lf)", &angle_deg) == 1) {
        angle_rad = angle_deg * (M_PI / 180.0);
        return sin(angle_rad);
    } else if (strncmp(expression, "cos", 3) == 0 && sscanf(expression, "cos(%lf)", &angle_deg) == 1) {
        angle_rad = angle_deg * (M_PI / 180.0);
        return cos(angle_rad);
    } else if (strncmp(expression, "tan", 3) == 0 && sscanf(expression, "tan(%lf)", &angle_deg) == 1) {
        
        if ((int)angle_deg % 180 == 90) return NAN; 
        angle_rad = angle_deg * (M_PI / 180.0);
        return tan(angle_rad);
    }

    return NAN; 
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t len = sizeof(client_addr);

    // 1. Create and configure UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // 2. Bind the socket
    bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("UDP Trigonometric Server is running on port %d\n", PORT);

    while(1) {
        printf("\nWaiting for an expression...\n");

        // 3. Receive expression from a client
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *) &client_addr, &len);
        buffer[n] = '\0';
        printf("Received expression: %s\n", buffer);

        // 4. Calculate the result
        double result = calculate(buffer);
        
        // 5. Prepare and send the result string
        char result_str[BUFFER_SIZE];
        if (isnan(result)) {
            sprintf(result_str, "Error: Invalid expression.");
        } else {
            sprintf(result_str, "%.4f", result); // Increased precision for trig results
        }
        sendto(sockfd, result_str, strlen(result_str), 0, (const struct sockaddr *) &client_addr, len);
        printf("Sent result: %s\n", result_str);
    }

    close(sockfd);
    return 0;
}