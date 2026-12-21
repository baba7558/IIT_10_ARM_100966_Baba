

#include <stdint.h>
#include"my_led.h"
#include "my_exti.h"

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif


volatile uint16_t flag=0;

int main(void)
{
	init_exti0_switch();
	led_init();

	while(1)
	{
		if(flag == 1)
		{
			led_on_pin(RED_LED);
			DelayMs(1000);
			led_off_pin(RED_LED);
			DelayMs(1000);
			flag=0;
		}
	}
}







