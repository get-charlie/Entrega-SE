#ifndef ADC_H
#define ADC_H

#include <stdint.h>

#define ADC_RESOLUTION_MAX 1023 
#define VREF_MV            5000  

void adc_init(void);

uint16_t adc_read_channel(uint8_t channel);

#endif
