#pragma config FOSC = HS        // Oscilador externo 20MHz
#pragma config WDTE = OFF       // Watchdog Timer deshabilitado
#pragma config PWRTE = OFF      // Power-up Timer deshabilitado
#pragma config MCLRE = ON       // RE3/MCLR pin function is MCLR
#pragma config CP = OFF         // Code Protection apagado
#pragma config CPD = OFF        // Data Code Protection apagado
#pragma config BOREN = OFF      // Brown Out Reset apagado
#pragma config IESO = OFF       // Internal External Switchover apagado
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor apagado
#pragma config LVP = OFF        // Low Voltage Programming apagado
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits

#include <xc.h>
#include <stdint.h>
#include "uart.h"
#include "timer.h"
#include "lamp_conf.h"
#include "persistence.h"
#include "i2c-v2.h"
#include "spi-master-v1.h"
#include "pwm.h"
#include "adc.h"

#include "temperature.h"
#include "humidity.h"
#include "light.h"
#include "co2.h"

#define NUM_LEDS    11

LampConf lamp_conf; // Configuracion global de la lampara

static void enable_interrupts(void){
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}

// Actualizacion de los LEDs por SPI
// He hecho que use el struct global para no pasarle parametros
// Hay que cambiarlo si movemos la funcion a otro modulo
static void set_led_color() {
    // Protocolo APA102
    spi_write_read(0x00); spi_write_read(0x00); spi_write_read(0x00); spi_write_read(0x00); // Start
    for(int i = 0; i < NUM_LEDS; i++){
         spi_write_read(0xE0 | (lamp_conf.bri & 0x1F)); // Header + Brillo
        spi_write_read(lamp_conf.b); // Blue
        spi_write_read(lamp_conf.g); // Green
        spi_write_read(lamp_conf.r); // Red
    }
    spi_write_read(0xFF); spi_write_read(0xFF); spi_write_read(0xFF); spi_write_read(0xFF); // End
}

// Proceso de un frame de uart y actiacion al recibirlo
// usa el buffer global definido en uart.h
static void process_incoming_frame() {
    uint8_t cmd = rx_buffer[2];
    switch (cmd) {
        case 0x04:      // Comando ventilador
            lamp_conf.fan_speed = rx_buffer[3];
            pwm_set_duty_cycle(lamp_conf.fan_speed);
            break;
        case 0x05:      // Comando leds
            lamp_conf.r = rx_buffer[3];
            lamp_conf.g = rx_buffer[4];
            lamp_conf.b = rx_buffer[5];
            lamp_conf.bri = rx_buffer[6];
            set_led_color(); // ya toma la configuracion global
            break;
        default:
            break;
    }
}

// Nuestra rutina de interrupción
static void __interrupt() isr(void) {
    //UART
    if (PIR1bits.RCIF && PIE1bits.RCIE){
        // activa la flag global frame_received
        uart_isr_handler();
    }
    //Timer0
    if (INTCONbits.T0IF && INTCONbits.T0IE){
        timer0_isr_handler();
    }
}

void main(void) {
    // init de todos los componetes
    uart_init();
    timer0_init();
    i2c_init();
    pwm_init();
    adc_init();
    light_init();
    spi_init();

    // guardamos la configuracion en la memoria no volatil
    get_lamp_conf(&lamp_conf);
    // actualizamos la lampara y el ventilador
    pwm_set_duty_cycle(lamp_conf.fan_speed);
    set_led_color();
    // Activamos interrupciones
    enable_interrupts();

    while (1) {
        // Proceso de un frame uart
        if (frame_received) {
            // 1. Limpiar bandera para permitir recibir la siguiente trama
            frame_received = false;
            // 2. Procesar la trama
            process_incoming_frame();
            // 3. Actualizar la memoria con la nueva configuracion de la lampara
            set_lamp_conf(&lamp_conf);
        }
        // Tomar muestra de ruido cada 10ms
        if (timer_flag_10ms) {
            timer_flag_10ms = false;
            sense_noise_task();
        }
        // Clasificar el sonido y enviar cada segundo
        if (timer_flag_1s) {
            timer_flag_1s = false;
            noise_task();
        }
        // Cada 5 segundos tomamos medidas de los sensores y procesamos sus datos
        if (timer_flag_5s) {
            timer_flag_5s = false;
            temperature_task();
            humidity_task();
            light_task();
            air_quality_task();
        }
    }
}


