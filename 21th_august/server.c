#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));

    printf("Server waiting...\n");

    while (1)
    {
        // Receive numbers
        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&client, &len);

        printf("Received: %s\n", buffer);

        int arr[5];

        // Convert string into 5 integers
        sscanf(buffer, "%d %d %d %d %d",
               &arr[0], &arr[1], &arr[2], &arr[3], &arr[4]);

        // Sort using bubble sort
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4 - i; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }

        // Create sorted string
        sprintf(buffer, "%d %d %d %d %d",
                arr[0], arr[1], arr[2], arr[3], arr[4]);

        // Send sorted numbers back
        sendto(sockfd, buffer, strlen(buffer) + 1, 0,
               (struct sockaddr *)&client, len);

        printf("Sorted and sent: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}