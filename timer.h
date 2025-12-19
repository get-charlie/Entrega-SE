#ifndef TIMER_H
#define	TIMER_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

// Banderas para sincronizar tareas en el main
volatile bool timer_flag_10ms; // Se activa cada 10ms (Muestreo Ruido)
volatile bool timer_flag_1s;   // Se activa cada 1s (Procesar Ruido)
volatile bool timer_flag_5s;   // Se activa cada 5s (Sensores Temp/Hum/CO2)

// Prototipos
void timer0_init(void);
void timer0_isr_handler(void);

#endif	/* TIMER_H */