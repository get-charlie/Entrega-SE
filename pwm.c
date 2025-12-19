#include "pwm.h"

#define _XTAL_FREQ 20000000

void pwm_init(void) {
    
    // Configurar como entrada antes de init
    TRISCbits.TRISC2 = 1; 

    // Queremos 20 kHz. Fosc = 20MHz.
    // Periodo = (PR2 + 1) * 4 * Tosc * TMR2_Prescaler
    // 50us = (249 + 1) * 4 * 50ns * 1
    PR2 = 255; 

    // Configurar el Módulo CCP1 en modo PWM
    // 3-0 (CCP1M): 1100 = Modo PWM
    // 5-4 (DC1B):  00
    CCP1CONbits.CCP1M = 0b1100;
    CCP1CONbits.DC1B = 0;

    // Configurar el Timer 2
    T2CONbits.T2CKPS = 0b00;
    T2CONbits.TMR2ON = 1;

    pwm_set_duty_cycle(0);

    // Configuramos como salida
    TRISCbits.TRISC2 = 0; 
}

void pwm_set_duty_cycle(uint8_t percent) {
    // limitamos a 100%
    if (percent > 100) {
        percent = 100;
    }

    // Duty Cycle
    uint16_t pwm_value = (uint16_t)percent * 10;
    
    CCPR1L = (pwm_value >> 2);
    CCP1CONbits.DC1B = (pwm_value & 0x03);
}



