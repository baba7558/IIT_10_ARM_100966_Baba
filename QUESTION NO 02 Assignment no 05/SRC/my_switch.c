

#include "my_switch.h"

void switch_init()
{

	RCC->AHB1ENR |= BV(0);
	GPIOA->MODER &= ~( BV(0) | BV(1));
	GPIOA->OTYPER &= ~BV(0); 
	GPIOA->OSPEEDR &= ~( BV(0) | BV(1));
	GPIOA->PUPDR &= ~( BV(0) | BV(1));
}

int check_switch_press()
{
	return BV(0)& GPIOA->IDR ? 1 : 0 ;
	
}
