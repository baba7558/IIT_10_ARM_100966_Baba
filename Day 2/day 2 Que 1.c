#include<stdio.h>
# define BV(n) 1<<n
int main()
{
    int a,b,mask,val,n;
    n=8;
    a=0xFAFAFA;
    a=a & ~(BV(8)|BV(9)|BV(10)|BV(11));
    printf("%d\n",a);
    mask=0x800000;
    while(mask)
    {
        if(a & mask)
        {
            printf("1 ");
        }
        else
        {
            printf("0 ");
        }
        mask>>=1;
    }
    printf("\na=%x",a);
}