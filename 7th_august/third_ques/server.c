#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd,(struct sockaddr*)&server,sizeof(server));

    while(1)
    {
        recvfrom(sockfd,buffer,sizeof(buffer),0,
                (struct sockaddr*)&client,&len);

        printf("Client: %s",buffer);

        if(strncmp(buffer,"stop",4)==0)
            break;

        printf("Reply: ");
        fgets(buffer,sizeof(buffer),stdin);

        sendto(sockfd,buffer,strlen(buffer)+1,0,
               (struct sockaddr*)&client,len);

        if(strncmp(buffer,"stop",4)==0)
            break;
    }

    close(sockfd);

    return 0;
}