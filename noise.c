#include "noise.h"
#include "uart.h"
#include "adc.h"

// Variable para el mayor sonido medido en el intervalo
static uint16_t max_noise = 0;

// Medicion de ruido
void sense_noise_task()
{
    uint16_t cur_noise = adc_read_channel(NOISE_SENSOR_CHANNEL);
    if(cur_noise > max_noise){
        max_noise = cur_noise;
    }
}

// Clasificacion
void noise_task()
{
    if(max_noise <= MAX_LOW_VAL){
        uart_send_noise(LOW_NOISE);
    }
    else if(max_noise <= MAX_MID_VAL){
        uart_send_noise(MID_NOISE);
    }
    else {
        uart_send_noise(HIGH_NOISE);
    }
    max_noise = 0;
}
