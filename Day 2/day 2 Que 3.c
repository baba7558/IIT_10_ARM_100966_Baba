#include<stdio.h>
#define BV(n) 1<<n
int main()
{
    int val,a,b,n;
    n=8;
    a=0x104A0000;
    b=0x52;
    val=a&~(BV(8)|BV(9)|BV(10)|BV(11)|BV(12)|BV(13)|BV(14)|BV(15))|b<<8;
    printf("written value:0x%x",val);

}