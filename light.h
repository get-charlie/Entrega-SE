#ifndef LIGHT_H
#define	LIGHT_H

#include <xc.h>
#include <stdint.h>

// Dirección I2C del sensor (7 bits: 0x10)
#define VEML7700_ADDR_W 0x20
#define VEML7700_ADDR_R 0x21

// Registros del sensor
#define VEML7700_REG_ALS_CONF 0x00
#define VEML7700_REG_ALS      0x04

void light_init(void);

void light_task(void);

#endif	/* LIGHT_H */
