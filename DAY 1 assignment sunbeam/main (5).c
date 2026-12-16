
#include<stdio.h>

void caseconv(unsigned char c)
{
    printf("Result: %c", c ^ 32);
}

int main()
{
    unsigned char c;

    printf("Enter character:\n");
    scanf(" %c", &c);

    caseconv(c);

    return 0;
}
