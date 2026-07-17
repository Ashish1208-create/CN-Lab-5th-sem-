#include <stdio.h>

struct pkt
{
    char ch1;
    char ch2[2];
    char ch3;
};

int main()
{

    int num;
    struct pkt p;

    printf("Enter a number: ");
    scanf("%d", &num);

    p.ch1 = (num >> 24) & 0xFF;
    p.ch2[0] = (num >> 16) & 0xFF;
    p.ch2[1] = (num >> 8) & 0xFF;
    p.ch3 = num & 0xFF;

    printf("ch1 : %u \n", p.ch1);
    printf("ch2[0] : %u \n", p.ch2[0]);
    printf("ch2[1] : %u \n", p.ch2[1]);
    printf("ch3 : %u \n", p.ch3);

    int result = ((p.ch1 << 24) | (p.ch2[0] << 16) | (p.ch2[1] << 8) | p.ch3);

    printf("original reconstructed : %d", result);

    return 0;
}
