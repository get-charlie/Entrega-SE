#ifndef UART_H
#define	UART_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

#include "noise.h" // para los niveles de ruido de la función noise

// --- Variables de Recepción ---
#define RX_BUFFER_SIZE  16
volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
volatile bool frame_received = false;

// Variables internas de la máquina de estados de recepción
static uint8_t rx_index = 0;
static uint8_t rx_expected_len = 0;

// Variable externa para leer el último dato recibido (demo)
extern volatile uint8_t uart_rx_buffer;
extern volatile uint8_t uart_data_ready;

// Definición de frecuencia para cálculos si fueran necesarios (20MHz)
#define _XTAL_FREQ 20000000

// Prototipos de funciones
void uart_init(void);

void uart_write_byte(uint8_t data);

void uart_isr_handler(void);

void uart_send_noise(NoiseLVL lvl);

void uart_send_brightness(uint16_t lvl);

void uart_send_CO2(uint16_t lvl);

void uart_send_humidity(uint16_t lvl);

void uart_send_temperature(uint8_t lvl);

#endif	/* UART_H */