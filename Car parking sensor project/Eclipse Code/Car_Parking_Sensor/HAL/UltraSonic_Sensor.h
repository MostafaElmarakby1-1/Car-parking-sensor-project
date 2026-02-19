

#ifndef HAL_ULTRASONIC_SENSOR_H_
#define HAL_ULTRASONIC_SENSOR_H_

#include "../MCAL/std_types.h"
#include "../MCAL/gpio.h"

#define ULTRASONIC_TRIGGER_port_id PORTD_ID
#define ULTRASONIC_ECHO_port_id    PORTD_ID
#define ULTRASONIC_ECHO_pin_id     PIN6_ID
#define ULTRASONIC_TRIGGER_pin_id  PIN7_ID

void ULTRASONIC_init(void);

void ULTRASONIC_Trigger(void);


uint16 ULTRASONIC_Read_Distance(void);

void ULTRASONIC_Edge_Processing(void);







#endif /* HAL_ULTRASONIC_SENSOR_H_ */
