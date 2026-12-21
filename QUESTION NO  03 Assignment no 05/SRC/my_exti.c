#include "my_switch.h"
#include "my_led.h"
#include "my_exti.h"

volatile uint32_t press_count = 0;
void init_exti0_switch(void)
{

    switch_init();

    RCC->APB2ENR |= BV(14);
    SYSCFG->EXTICR[0] &= ~(0xFU);
    EXTI->RTSR |= BV(0);
    EXTI->FTSR &= ~BV(0);
    EXTI->PR = BV(0);
    EXTI->IMR |= BV(0);
    NVIC_ClearPendingIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI0_IRQn);
}
void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & BV(0))
    {

        EXTI->PR = BV(0);
        press_count++;

        if (press_count >= 3)
        {

            GPIOD->ODR ^= BV(14);


            press_count = 0;
        }
    }
}

