#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter 5 numbers: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Remove newline
    buffer[strcspn(buffer, "\n")] = '\0';

    // Send numbers to server
    sendto(sockfd, buffer, strlen(buffer) + 1, 0,
           (struct sockaddr *)&server, sizeof(server));

    // Receive sorted numbers
    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&server, &len);

    printf("Sorted numbers: %s\n", buffer);

    close(sockfd);

    return 0;
}