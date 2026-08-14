#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("172.20.10.12");

    printf("Enter Message: ");
    fgets(buffer,sizeof(buffer),stdin);

    sendto(sockfd,buffer,strlen(buffer)+1,0,
           (struct sockaddr*)&server,sizeof(server));

    recvfrom(sockfd,buffer,sizeof(buffer),0,
             (struct sockaddr*)&server,&len);

    printf("Server Reply: %s\n",buffer);

    close(sockfd);

    return 0;
}
