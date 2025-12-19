/* 
 * File:   temperature.h
 * Author: carlos
 *
 * Created on 10 December 2025, 20:37
 */

#ifndef TEMPERATURE_H
#define	TEMPERATURE_H

#define TEMPERATURE_SENSOR_CHANNEL      1
#define LM35_SCALE_FACTOR               10    // 10 mV/°C

#include <stdint.h>

void temperature_task();

#endif	/* TEMPERATURE_H */

