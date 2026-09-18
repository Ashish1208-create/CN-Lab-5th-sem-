#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;

    int n, arr[100];
    int min, max;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Enter size of array: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    send(sock, &n, sizeof(n), 0);
    send(sock, arr, sizeof(int) * n, 0);

    recv(sock, &min, sizeof(min), 0);
    recv(sock, &max, sizeof(max), 0);

    printf("Minimum = %d\n", min);
    printf("Maximum = %d\n", max);

    close(sock);

    return 0;
}