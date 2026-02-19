/*
 * LED.c
 *
 * LED Driver - Source File
 */

#include "../HAL/LED.h"

/*******************************************************************************
 *                      Global Variables
 *******************************************************************************/

/* LED configurations (customizable by user) */
static LED_ConfigType g_ledConfigs[LED_TOTAL] =
{
    /* port_id, pin_id, logic */
    {PORTC_ID, PIN0_ID, LED_POSITIVE_LOGIC},  // LED_RED
    {PORTC_ID, PIN1_ID, LED_POSITIVE_LOGIC},  // LED_GREEN
    {PORTC_ID, PIN2_ID, LED_POSITIVE_LOGIC}   // LED_BLUE
};

/*******************************************************************************
 *                      Functions Definitions
 *******************************************************************************/

void LEDS_init(void)
{
    for(uint8 i = 0; i < LED_TOTAL; i++)
    {
        /* Set pin as output */
        GPIO_setupPinDirection(g_ledConfigs[i].port_id, g_ledConfigs[i].pin_id, PIN_OUTPUT);

        /* Turn LED OFF initially */
        if(g_ledConfigs[i].logic == LED_POSITIVE_LOGIC)
        {
            GPIO_writePin(g_ledConfigs[i].port_id, g_ledConfigs[i].pin_id, LOGIC_LOW);
        }
        else
        {
            GPIO_writePin(g_ledConfigs[i].port_id, g_ledConfigs[i].pin_id, LOGIC_HIGH);
        }
    }
}

void LED_on(LED_ID id)
{
    if(g_ledConfigs[id].logic == LED_POSITIVE_LOGIC)
    {
        GPIO_writePin(g_ledConfigs[id].port_id, g_ledConfigs[id].pin_id, LOGIC_HIGH);
    }
    else
    {
        GPIO_writePin(g_ledConfigs[id].port_id, g_ledConfigs[id].pin_id, LOGIC_LOW);
    }
}

void LED_off(LED_ID id)
{
    if(g_ledConfigs[id].logic == LED_POSITIVE_LOGIC)
    {
        GPIO_writePin(g_ledConfigs[id].port_id, g_ledConfigs[id].pin_id, LOGIC_LOW);
    }
    else
    {
        GPIO_writePin(g_ledConfigs[id].port_id, g_ledConfigs[id].pin_id, LOGIC_HIGH);
    }
}
