#include "gpio.h"
#include "bsp_gpio.h"

void gpio_set_red(uint8_t val)
{
    bsp_gpio_set_bit(RED, val);
}

void gpio_set_green(uint8_t val)
{
    bsp_gpio_set_bit(GREEN, val);
}

void gpio_set_re(uint8_t val)
{
    bsp_gpio_set_bit(RE, val);
}
