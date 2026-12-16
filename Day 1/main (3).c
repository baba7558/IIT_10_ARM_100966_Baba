#include <stdio.h>

#define bv(n) (1u << (n))

void printBinary(unsigned char value)
{
    unsigned char mask = 0x80;

    while (mask != 0) {
        if (value & mask)
            printf("1");
        else
            printf("0");

        mask >>= 1;
    }
}

int main(void)
{
    int input, n;
    unsigned char num, reg;

    printf("Enter a number (0-255): ");
    if (scanf("%d", &input) != 1 || input < 0 || input > 255) {
        printf("Please enter a number from 0 to 255.\n");
        return 1;
    }

    num = (unsigned char)input;

    printf("Number in binary: ");
    printBinary(num);

    printf("\nEnter the bit position n (0-7): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 7) {
        printf("Please enter a bit position from 0 to 7.\n");
        return 1;
    }

    printf("\nBefore operation: ");
    printBinary(num);

    printf("\nThe %d-th bit is ", n);
    if (num & bv(n))
        printf("SET\n");
    else
        printf("CLEAR\n");

    reg = num | bv(n);
    printf("\nAfter setting bit %d:  ", n);
    printBinary(reg);

    reg = num & (unsigned char)~bv(n);
    printf("\nAfter clearing bit %d: ", n);
    printBinary(reg);

    reg = num ^ bv(n);
    printf("\nAfter toggling bit %d: ", n);
    printBinary(reg);

    printf("\n");
    return 0;
}