#include "timer.h"

// Definición de frecuencia para cálculos (20MHz)
#define _XTAL_FREQ 20000000

// Valor de recarga para 10ms aprox con Prescaler 256
// 256 - (10ms / (0.2us * 256)) = 61
#define TMR0_RELOAD_VAL 61

// Contadores internos para derivar tiempos mayores
static uint8_t count_1s = 0;   // Necesitamos llegar a 100 (100 * 10ms = 1s)
static uint16_t count_5s = 0;  // Necesitamos llegar a 500 (500 * 10ms = 5s)

void timer0_init(void) {
    // 1. Configurar el Timer0
    // OPTION_REG (Registro de opciones)
    // Bit 5 (T0CS): 0 = Reloj interno (Fosc/4)
    // Bit 3 (PSA):  0 = Prescaler asignado al Timer0
    // Bits 2-0 (PS): 111 = Prescaler 1:256
    OPTION_REGbits.T0CS = 0;
    OPTION_REGbits.PSA = 0;
    OPTION_REGbits.PS2 = 1;
    OPTION_REGbits.PS1 = 1;
    OPTION_REGbits.PS0 = 1;

    // 2. Cargar valor inicial
    TMR0 = TMR0_RELOAD_VAL;

    // 3. Limpiar bandera de interrupción
    INTCONbits.T0IF = 0;

    // 4. Habilitar interrupción del Timer0
    INTCONbits.T0IE = 1;
    
    // Habilitar Interrupciones Globales (generalmente se hace en el main, 
    // pero aseguramos que el flag específico esté listo)
}

void timer0_isr_handler(void) {
    // Verificar si la interrupción fue por Timer0
    // 1. Recargar el Timer0 INMEDIATAMENTE para mantener la precisión
    // Se suma al valor actual para compensar los ciclos perdidos en la latencia de interrupción
    TMR0 = TMR0_RELOAD_VAL; 
    
    // 2. Activar bandera de 10ms (Base de tiempo)
    timer_flag_10ms = true;

    // 3. Gestión del segundo (1s)
    count_1s++;
    if (count_1s >= 100) { // 100 interrupciones de 10ms = 1000ms
        timer_flag_1s = true;
        count_1s = 0;
    }

    // 4. Gestión de los 5 segundos (5s)
    count_5s++;
    if (count_5s >= 500) { // 500 interrupciones de 10ms = 5000ms
        timer_flag_5s = true;
        count_5s = 0;
    }

    // 5. Limpiar la bandera de interrupción
    INTCONbits.T0IF = 0;
}
