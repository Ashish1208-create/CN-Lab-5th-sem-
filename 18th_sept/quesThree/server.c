#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    int n;
    long long fact = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 5);

    printf("Server waiting...\n");

    client_fd = accept(server_fd, (struct sockaddr *)&client, &len);

    recv(client_fd, &n, sizeof(n), 0);

    for (int i = 1; i <= n; i++)
        fact *= i;

    send(client_fd, &fact, sizeof(fact), 0);

    close(client_fd);
    close(server_fd);

    return 0;
}