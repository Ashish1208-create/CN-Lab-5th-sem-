#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, bindfd;
    struct sockaddr_in my_addr, their_addr;
    char msg[100];

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Client address
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(6000);

    // Server address
    their_addr.sin_family = AF_INET;
    their_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    their_addr.sin_port = htons(6001);

    // Bind the client socket
    bindfd = bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr));

    printf("Socket return value = %d\n", sockfd);
    printf("Bind return value = %d\n", bindfd);

    printf("Enter the message: ");
    fgets(msg, sizeof(msg), stdin);

    sendto(sockfd,
           msg,
           strlen(msg),
           0,
           (struct sockaddr *)&their_addr,
           sizeof(their_addr));
 
    printf("Message sent successfully.\n");

    close(sockfd);

    return 0;
}