
#include<stdio.h>

void swap(int *a, int *b)
{
    *a = *a ^ *b;
    *b = *b ^ *a;
    *a = *a ^ *b;
}

int main()
{
    int a, b;

    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    printf("\nNumbers before swapping:\na=%d & b=%d\n", a, b);

    swap(&a, &b);

    printf("\nNumbers after swapping:\na=%d & b=%d\n", a, b);

    return 0;
}

