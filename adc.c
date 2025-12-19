#include <xc.h>
#include "adc.h"

#define _XTAL_FREQ 20000000 

void adc_init(void) {
    // Configuración de Pines
    TRISAbits.TRISA0 = 1; 
    TRISAbits.TRISA1 = 1; 
    TRISAbits.TRISA2 = 1;
    
    // Configurar Pines como Analógicos
    ANSELbits.ANS0 = 1;
    ANSELbits.ANS1 = 1;
    ANSELbits.ANS2 = 1;
    ANSELH = 0;        
    
    // Voltaje de Referencia
    ADCON1bits.VCFG0 = 0;
    ADCON1bits.VCFG1 = 0;
    
    // Reloj de Conversión (Tad)
    ADCON0bits.ADCS = 0b10;
    
    // Justificado a la Derecha
    ADCON1bits.ADFM = 1;
    
    // Encender
    ADCON0bits.ADON = 1;
    
    PIR1bits.ADIF = 0;
    PIE1bits.ADIE = 0; 
}

uint16_t adc_read_channel(uint8_t channel) {
    // Seleccionar Canal
    ADCON0 &= 0xC3;           
    ADCON0 |= (channel << 2); 
    
    // Tiempo de Adquisición (Tacq)
    __delay_us(5);
    
    // Iniciar Conversión
    ADCON0bits.GO = 1;
    
    // Polling
    while(ADCON0bits.GO);
    
    return ((uint16_t)ADRESH << 8) | ADRESL;
}
