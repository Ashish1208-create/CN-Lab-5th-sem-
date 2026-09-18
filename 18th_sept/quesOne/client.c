#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;
    char str[100];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    send(sock, str, strlen(str) + 1, 0);

    recv(sock, str, sizeof(str), 0);

    printf("Reversed string: %s\n", str);

    close(sock);

    return 0;
}