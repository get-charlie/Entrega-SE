#include "light.h"
#include "i2c-v2.h"
#include "uart.h"

#define _XTAL_FREQ 20000000

void light_init(void) {
    // 10 (Gain x1/8)
    // 0000 (100 ms) 
    // 0 (Power ON)
    
    // Byte bajo: 0x00 (IT=100ms, SD=0)
    // Byte alto: 0x10 (Gain=1/8, Reserved=0)
    
    i2c_start();
    if(i2c_write(VEML7700_ADDR_W)){
        i2c_write(0x00);
        
        i2c_write(0xC2);
        i2c_write(0x10);
    }
    i2c_stop();
}

void light_task(void) {
    uint8_t lsb, msb;
    uint16_t raw_lux = 0;

    i2c_start();
    i2c_write(VEML7700_ADDR_W);
    i2c_write(VEML7700_REG_ALS);
    
    i2c_rstart();
    if(i2c_write(VEML7700_ADDR_R)) {
        unsigned char lsb = i2c_read(1);
        unsigned char msb = i2c_read(0);
            
        raw_lux = (msb << 8) | lsb;
        
    } 
    i2c_stop();
    uart_send_brightness(raw_lux * 200);
}
