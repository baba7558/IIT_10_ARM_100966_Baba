#include <stdint.h>
#include "my_led.h"
#include "my_exti.h"

int main(void)
{

    led_init();


    led_off_pin(GREEN_LED);
    led_off_pin(ORANGE_LED);
    led_off_pin(BLUE_LED);
    init_exti0_switch();

    while (1)
    {
    }
}






