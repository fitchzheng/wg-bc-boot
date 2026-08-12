#include "section.h"
#include "led_ctrl.h"
#include "gpio.h"

// BC100M LEDs are active high on PC14 and PC15.
static void led_ctrl_set_red(int on)
{
    gpio_set_red((on != 0) ? 1U : 0U);
}

static void led_ctrl_set_green(int on)
{
    gpio_set_green((on != 0) ? 1U : 0U);
}

static void led_ctrl_set_led_off(void)
{
    gpio_set_red(0U);
    gpio_set_green(0U);
}

// Public function to control LEDs by mode and value
void led_ctrl_set_led(LED_CTRL_MODE_E mode, uint8_t val)
{
    switch (mode)
    {
    case LED_CTRL_RED:
        led_ctrl_set_red(val);
        break;

    case LED_CTRL_GREEN:
        led_ctrl_set_green(val);
        break;

    case LED_CTRL_LED_OFF:
        led_ctrl_set_led_off();
        break;

    default:
        // Invalid mode, do nothing
        break;
    }
}

static uint16_t cot = 0;
static uint16_t led_step = 0;
extern uint32_t get_ymodem_state_flag(void);
void led_rum(void)
{
    static uint16_t Delay_Value = 0;

    if(get_ymodem_state_flag())
    {
        Delay_Value = 10;
    }
    else
    {
        Delay_Value = 25;
    }
    
    if(++cot >= Delay_Value)
    {
        cot = 0;
        switch(led_step)
        {
            case 0:
                led_ctrl_set_led(LED_CTRL_GREEN, 0U);
                led_ctrl_set_led(LED_CTRL_RED, 1U);
                led_step = 1;
                break;
            case 1:
                led_ctrl_set_led(LED_CTRL_RED, 0U);
                led_ctrl_set_led(LED_CTRL_GREEN, 1U);
                led_step = 2;
                break;
            default:
                led_ctrl_set_led(LED_CTRL_LED_OFF, 0U);
                led_step = 0;
                break;
        }
    }

}

REG_TASK(20, led_rum)

