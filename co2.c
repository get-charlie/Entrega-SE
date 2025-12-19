#include "co2.h"
#include "i2c-v2.h"
#include "uart.h"

#define _XTAL_FREQ 20000000

void air_quality_task(void) {
    uint8_t buffer[9];
    uint16_t co2_pred;
    uint8_t status;
    
    i2c_start();
    
    i2c_write(IAQ_ADDR_R); 
   
    for (int i = 0; i < 8; i++) {
        buffer[i] = i2c_read(1);
    }
    buffer[8] = i2c_read(0);
    
    i2c_stop();
    
    co2_pred = ((uint16_t)buffer[0] << 8) | buffer[1];
    status = buffer[2];
    
    if (status == 0x00 || status == 0x10) {
        uart_send_CO2(co2_pred);
    }
}
