/*
 * LED.h
 *
 * LED Driver - Header File
 */

#ifndef LED_H_
#define LED_H_

#include "../MCAL/std_types.h"
#include "../MCAL/gpio.h"

/*******************************************************************************
 *                      Types Declaration
 *******************************************************************************/

/* Enum for LED identifiers */
typedef enum
{
    LED_RED,
    LED_GREEN,
    LED_BLUE,
    LED_TOTAL
} LED_ID;

/* LED logic type */
typedef enum
{
    LED_POSITIVE_LOGIC, /* LED turns ON with HIGH signal */
    LED_NEGATIVE_LOGIC  /* LED turns ON with LOW signal  */
} LED_LogicType;

/* LED configuration structure */
typedef struct
{
    uint8 port_id;       /* Port where LED is connected (PORTA_ID, PORTB_ID, etc.) */
    uint8 pin_id;        /* Pin number where LED is connected (PIN0_ID..PIN7_ID) */
    LED_LogicType logic; /* Connection type (positive or negative logic) */
} LED_ConfigType;

/*******************************************************************************
 *                      Function Prototypes
 *******************************************************************************/

/*
 * Initialize all LEDs:
 *  - Set pin directions as output
 *  - Turn all LEDs off
 */
void LEDS_init(void);

/*
 * Turn ON the given LED
 */
void LED_on(LED_ID id);

/*
 * Turn OFF the given LED
 */
void LED_off(LED_ID id);

#endif /* LED_H_ */
