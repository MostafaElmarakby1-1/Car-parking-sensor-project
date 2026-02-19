
#include "../HAL/buzzer.h"
#include "../MCAL/gpio.h"

void Buzzer_init(void)
{

	GPIO_setupPinDirection(buzzer_port_id ,buzzer_pin_id,PIN_OUTPUT);
	GPIO_writePin(buzzer_port_id ,buzzer_pin_id,LOGIC_LOW);


}
void Buzzer_on(void)
{

	GPIO_writePin(buzzer_port_id ,buzzer_pin_id,LOGIC_HIGH);

}
void Buzzer_off(void)
{

	GPIO_writePin(buzzer_port_id ,buzzer_pin_id,LOGIC_LOW);

}
