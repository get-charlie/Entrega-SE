#include "humidity.h"
#include "adc.h"
#include "uart.h"

void humidity_task(void) {
    unsigned int adc_hum = adc_read_channel(HUMIDITY_SENSOR_CHANNEL);
        long rh = 0;
        
        if (adc_hum > 164) {
            // (ADC - 164) / 6.34, multiplicamos por 100 para quitar decimales
            rh = ((long)(adc_hum - 164) * 100) / 634;
        } else {
            rh = 0; // Por debajo del offset
        }
        if(rh > 100) rh = 100;
    
    uart_send_humidity(rh);
}
