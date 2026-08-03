#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <winsock2.h>

int main()
{
    // WSADATA wsa;
    // WSAStartup(MAKEWORD(2,2), &wsa);

    int sockfd, bindfd;
    char buf[100];
    struct sockaddr_in my addr, their addr;
    char msg[100];



    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    their_addr.sin_family = AF_INET;
    their_addr.sin_addr.s_addr = inet_addr(127.0.0.1);
    their_addr.sin_port = 6001;

    bindfd = bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr));
    printf("socket return value and bind return value : %d & %d\n", sockfd, bindfd);

    printf("Enter the msg");
    gets(msg);

    sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr*)&their_addr.sizeof(their_addr));


    printf("%d\n", sfd);

    closesocket(sfd);

    // WSACleanup();

    return 0;
}