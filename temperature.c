#include "temperature.h"
#include "adc.h"
#include "uart.h"

void temperature_task(){
    uint16_t raw_temp = adc_read_channel(TEMPERATURE_SENSOR_CHANNEL);

    int32_t mv_out = ((uint32_t) raw_temp * VREF_MV) / ADC_RESOLUTION_MAX;

    int16_t celsius = (int16_t)(mv_out / LM35_SCALE_FACTOR);

    // Temperatura máxima leida por el sensor
    if(celsius > 150){
        celsius = 150;
    }
    
    uart_send_temperature(celsius);
}


