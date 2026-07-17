#include <stdio.h>

int main()
{
    printf("Enter a number: ");
    int num;
    scanf("%d", &num);
    
    int b1 = (num >> 24) & 0xFF;
    int b2 = (num >> 16) & 0xFF;
    int b3 = (num >> 8) & 0xFF;
    int b4 = num & 0xFF;
    
    printf("Extracted byte: \n");
    
    printf("byte 1: %d \n", b1);
    printf("byte 2: %d \n", b2);
    printf("byte 3: %d \n", b3);
    printf("byte 4: %d \n", b4);

    return 0;
}