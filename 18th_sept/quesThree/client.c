#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;

    int n;
    long long fact;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Enter a number: ");
    scanf("%d", &n);

    send(sock, &n, sizeof(n), 0);

    recv(sock, &fact, sizeof(fact), 0);

    printf("Factorial = %lld\n", fact);

    close(sock);

    return 0;
}