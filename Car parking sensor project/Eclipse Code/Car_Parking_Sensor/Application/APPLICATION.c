
/*Mostafa_Elmarakby*/




#include<util/delay.h>
#include <avr/interrupt.h>
#include "../HAL/buzzer.h"
#include "../HAL/lcd.h"
#include "../HAL/LED.h"
#include "../MCAL/ADC.h"
#include "../MCAL/common_macros.h"
#include "../MCAL/gpio.h"
#include "../MCAL/std_types.h"
#include "avr/io.h"
#include "../HAL/UltraSonic_Sensor.h"
#include "../MCAL/icu.h"




volatile uint8 APP_g_distance = 0;
volatile uint8 Stop_Flag = 0;

int main(void)
{
	ADC_init();
	Buzzer_init();
	LCD_init();
	LEDS_init();
	ULTRASONIC_init();
	SREG|=(1<<7);
	LCD_clearScreen();
	while(1)
	{


		LCD_displayStringRowColumn(0, 0, "Distance = ");
		LCD_intgerToString(APP_g_distance);
		LCD_displayString(" CM ");




		APP_g_distance= ULTRASONIC_Read_Distance();

		if(APP_g_distance>20)
		{

			Buzzer_off();
			LED_off(LED_RED);
			LED_off(LED_GREEN);
			LED_off(LED_BLUE);


		}
		else if ((APP_g_distance<=20)&&(APP_g_distance>=16))
		{
			Buzzer_off();
			LED_on(LED_RED);
			LED_off(LED_GREEN);
			LED_off(LED_BLUE);


		}
		else if ((APP_g_distance<=15)&&(APP_g_distance>=11))
		{
			Buzzer_off();
			LED_on(LED_RED);
			LED_on(LED_GREEN);
			LED_off(LED_BLUE);


		}
		else if ((APP_g_distance<=10)&&(APP_g_distance>=6))
		{
			Buzzer_off();
			LED_on(LED_RED);
			LED_on(LED_GREEN);
			LED_on(LED_BLUE);


		}
		else if ((APP_g_distance<=5))
		{


			Stop_Flag=1;
			while((APP_g_distance<=5))
			{
				APP_g_distance= ULTRASONIC_Read_Distance();
				LCD_displayStringRowColumn(0, 0, "Distance = ");
				LCD_intgerToString(APP_g_distance);
				LCD_displayString(" CM ");
				LCD_displayStringRowColumn(1, 0, "!!! STOP !!!");
				Buzzer_on();
				LED_on(LED_RED);
				LED_on(LED_GREEN);
				LED_on(LED_BLUE);
				_delay_ms(200);
				Buzzer_off();
				LED_off(LED_RED);
				LED_off(LED_GREEN);
				LED_off(LED_BLUE);

			}
			LCD_displayStringRowColumn(1, 0, "                ");




		}



	}
}
