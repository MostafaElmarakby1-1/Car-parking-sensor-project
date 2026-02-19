

#ifndef HAL_BUZZER_H_
#define HAL_BUZZER_H_

#include "../MCAL/std_types.h"

#define buzzer_port_id PORTC_ID
#define buzzer_pin_id  PIN5_ID
void Buzzer_init(void);
void Buzzer_on(void);
void Buzzer_off(void);

#endif
