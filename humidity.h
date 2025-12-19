/* 
 * File:   humidity.h
 * Author: carlos
 *
 * Created on 10 December 2025, 21:29
 */

#ifndef HUMIDITY_H
#define	HUMIDITY_H

#include <stdint.h>

#define HUMIDITY_SENSOR_CHANNEL  2


#define RH_OFFSET_SCALED_RAW     160L   // 0.16 * 1000 (0.16 Vout/Vsupply)
#define RH_SLOPE_INV_SCALED      161L   // 1 / 0.0062 (aproximadamente)

void humidity_task();

#endif	/* HUMIDITY_H */

