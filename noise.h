/* 
 * File:   noise.h
 * Author: carlos
 *
 * Created on 10 December 2025, 19:32
 */

#ifndef NOISE_H
#define	NOISE_H

#include <stdint.h>

#define NOISE_SENSOR_CHANNEL        0



void sense_noise_task();

void noise_task();

// Los niveles de ruido que se van a mandar por la uart
typedef enum {
    LOW_NOISE = 0,
    MID_NOISE = 1,
    HIGH_NOISE = 2
} NoiseLVL;

#define MAX_LOW_VAL 400
#define MAX_MID_VAL 900

#endif	/* NOISE_H */

