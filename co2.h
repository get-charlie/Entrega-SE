#ifndef CO2_H
#define	CO2_H

#include <xc.h>
#include <stdint.h>

// Dirección I2C del sensor iAQ-Core
// Dirección 7-bit: 0x5A
// Lectura (Read): (0x5A << 1) | 1 = 0xB5
#define IAQ_ADDR_R 0xB5

void co2_init(void);

void air_quality_task(void);

#endif	/* CO2_H */
