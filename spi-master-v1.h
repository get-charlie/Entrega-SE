/* 
 * File:   spi-master-v1.h
 * Author: norberto
 *
 * Created on 12 de julio de 2022, 11:15
 */

#ifndef SPI_MASTER_V1_H
#define	SPI_MASTER_V1_H

// #define spi_clk PORTCbits.RC5
// Pin 12 del PIC16F886 es RC1
#define spi_clk PORTCbits.RC1

// #define spi_dat_out PORTCbits.RC0
// Pin 16 del PIC16F886 es RC5
#define spi_dat_out PORTCbits.RC5

// #define spi_dat_in PORTAbits.RA5
#define spi_dat_in  PORTAbits.RA5

void spi_init(void);
char spi_write_read(char one_byte);

#endif	/* SPI_MASTER_V1_H */

