#include<stdio.h>
int main()
{
    int val,reg,a;
    reg= 0x104A0FCA;
    int mask=0x3F;
    val= reg>>19 & mask;
      printf("0x0%x",val);


}