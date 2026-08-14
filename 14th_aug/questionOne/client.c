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

    while(1)
    {
        printf("You: ");
        fgets(buffer,sizeof(buffer),stdin);

        sendto(sockfd,buffer,strlen(buffer)+1,0,
               (struct sockaddr*)&server,sizeof(server));

        if(strncmp(buffer,"stop",4)==0)
            break;

        recvfrom(sockfd,buffer,sizeof(buffer),0,
                (struct sockaddr*)&server,&len);

        printf("Server: %s",buffer);

        if(strncmp(buffer,"stop",4)==0)
            break;
    }

    close(sockfd);

    return 0;
}