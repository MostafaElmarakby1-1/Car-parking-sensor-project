
#include "../HAL/UltraSonic_Sensor.h"
#include "../MCAL/icu.h"
#include <util/delay.h>




 volatile uint8 g_edgeCount=0;
 volatile uint16 g_timeHigh=0;




static ICU_ConfigType g_ultrasonic_ICU_Config =
{
    F_CPU_8,
    RAISING
};






void ULTRASONIC_init(void)
{

	 ICU_init(&g_ultrasonic_ICU_Config);
	 ICU_setCallBack(ULTRASONIC_Edge_Processing);
	GPIO_setupPinDirection(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id,PIN_OUTPUT);
	GPIO_setupPinDirection(ULTRASONIC_ECHO_port_id,ULTRASONIC_ECHO_pin_id,PIN_INPUT);
}

void ULTRASONIC_Trigger(void)
{

	//Send the trigger pulse to the ultrasonic sensor.
	GPIO_writePin(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id,LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id,LOGIC_LOW);

}






uint16 ULTRASONIC_Read_Distance(void)
{



	  uint16 distance=0;
	  g_edgeCount = 0;
	  ULTRASONIC_Trigger();
	  distance=(uint16)(g_timeHigh / 117.6); // Start the measurement process via the ICU driver.

	  return (distance+1);




}
void ULTRASONIC_Edge_Processing(void)
{
	   g_edgeCount++;
	if(g_edgeCount == 1)
	{
		/*
		 * Clear the timer counter register to start measurements from the
		 * first detected rising edge
		 */
		ICU_clearTimerValue();
		/* Detect falling edge */
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_edgeCount == 2)
	{

		/* Store the High time value */
		g_timeHigh = ICU_getInputCaptureValue();
		/* Detect rising edge */
		ICU_setEdgeDetectionType(RAISING);
	}



}

