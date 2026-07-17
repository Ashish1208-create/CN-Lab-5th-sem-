#include <stdio.h>

int main()
{
    int x = 1;

    if (*(char *)&x)
    {
        printf("Host machine is little Endian");
    }
    else
    {
        printf("Host machine is big Endian");
    }

    int num;
    printf("Enter a number: \n");
    scanf("%d", &num);

    int b1 = (num >> 24) & 0xFF;
    int b2 = (num >> 16) & 0xFF;
    int b3 = (num >> 8) & 0xFF;
    int b4 = num & 0xFF;
    
    printf("Little endian: \n");
    
    printf("byte 1: %d -- LSB\n", b1);
    printf("byte 2: %d \n", b2);
    printf("byte 3: %d \n", b3);
    printf("byte 4: %d -- MSB\n", b4);

    printf("Big Endian: \n");
    printf("byte 1: %d -- MSB\n", b4);
    printf("byte 2: %d \n", b3);
    printf("byte 3: %d \n", b2);
    printf("byte 4: %d -- LSB\n", b1);
    return 0;
}