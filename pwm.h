#ifndef PWM_H
#define	PWM_H

#include <xc.h>
#include <stdint.h>

void pwm_init(void);

void pwm_set_duty_cycle(uint8_t percent);

#endif	/* PWM_H */
