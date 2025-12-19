#include "uart.h"

typedef enum {
    STATE_WAIT_HEADER,
    STATE_WAIT_LEN,
    STATE_READ_DATA
} UartState;

static UartState rx_state = STATE_WAIT_HEADER;

void uart_init(void) {
    // 1. Configuraci�n de pines (TX=RC6, RX=RC7)
    TRISCbits.TRISC6 = 0;   // TX como salida
    TRISCbits.TRISC7 = 1;   // RX como entrada

    // 2. Configuraci�n de Velocidad (Baud Rate)
    // Para 20MHz y 9600 baudios, SPBRG = 129 con BRGH = 1
    SPBRG = 129;
    
    // 3. Configuraci�n de Transmisi�n (TXSTA)
    TXSTAbits.BRGH = 1;     // Alta velocidad
    TXSTAbits.SYNC = 0;     // Modo as�ncrono
    TXSTAbits.TXEN = 1;     // Habilitar transmisi�n

    // 4. Configuraci�n de Recepci�n (RCSTA)
    RCSTAbits.SPEN = 1;     // Habilitar puerto serie
    RCSTAbits.CREN = 1;     // Habilitar recepci�n continua

    // 5. Configuraci�n de Interrupciones
    PIE1bits.RCIE = 1;      // Habilitar interrupci�n por recepci�n UART
    INTCONbits.PEIE = 1;    // Habilitar interrupciones de perif�ricos
    INTCONbits.GIE = 1;     // Habilitar interrupciones globales
}

void uart_write_byte(uint8_t data) {
    // Esperar a que el buffer de transmisi�n est� vac�o (TXIF = 1)
    while (!PIR1bits.TXIF);
    // Escribir el dato en el registro de transmisi�n
    TXREG = data;
}

void uart_isr_handler(void) {  
    // Manejo de errores de hardware
    if (RCSTAbits.OERR) {
        RCSTAbits.CREN = 0;
        RCSTAbits.CREN = 1;
        rx_state = STATE_WAIT_HEADER; // Reiniciar m�quina de estados
    }
        
    if (RCSTAbits.FERR) {
        uint8_t dummy = RCREG;
        rx_state = STATE_WAIT_HEADER; // Reiniciar por error de trama
        return;
    }

    // Leer dato recibido
    uint8_t byte = RCREG;

    // Si ya tenemos una trama esperando procesarse en el main, 
    // ignoramos nuevos datos para proteger el buffer (o implementamos buffer circular)
    if (frame_received) {
        return; 
    }

    // M�quina de estados
    switch (rx_state) {
        case STATE_WAIT_HEADER:
            if (byte == 0xAA) {
                rx_index = 0;
                rx_buffer[rx_index++] = byte; // Guardar cabecera (pos 0)
                rx_state = STATE_WAIT_LEN;
            }
            break;

        case STATE_WAIT_LEN:
            // Seg�n tu especificaci�n, este byte es la longitud TOTAL de la trama
            if (byte + 5 > RX_BUFFER_SIZE) { 
                
                // Longitud inv�lida (muy grande o menor a la m�nima cabecera+len+cmd)
                rx_state = STATE_WAIT_HEADER;
            } else {
                rx_buffer[rx_index++] = byte; // Guardar longitud (pos 1)
                rx_expected_len = byte + 5;
                rx_state = STATE_READ_DATA;
            }
            break;

        case STATE_READ_DATA:
            rx_buffer[rx_index++] = byte;
            
            // Verificar si hemos llegado al final de la trama
            if (rx_index >= rx_expected_len) {
                frame_received = true;        // Avisar al main
                rx_state = STATE_WAIT_HEADER; // Resetear para la pr�xima
            }
            break;
    }
}

// esto tomara los valores de ruido definidos en noise.h
void uart_send_noise(NoiseLVL lvl){
    uart_write_byte(0xAA);  // Cabecera
    uart_write_byte(2);     // Enviar longitud del mensaje
    uart_write_byte(0x00);   // Comando
    uart_write_byte((uint8_t)lvl);
    uart_write_byte(0x00);  // CRC
    uart_write_byte(0x00);
}

void uart_send_brightness(uint16_t lvl){
    uart_write_byte(0xAA);  // Cabecera
    uart_write_byte(3);     // Enviar longitud del mensaje
    uart_write_byte(0x01);  // Comando
    
    uint8_t hb = (uint8_t)(lvl>>8);
    uart_write_byte(hb);    // Enviar parte alta
    uint8_t lb = (uint8_t)lvl;
    uart_write_byte(lb);    // Enviar parte baja
   
    
    
    uart_write_byte(0x00);  // CRC
    uart_write_byte(0x00);
}

void uart_send_CO2(uint16_t lvl){
    uart_write_byte(0xAA);  // Cabecera
    uart_write_byte(3);     // Enviar longitud del mensaje
    uart_write_byte(0x02);  // Comando
    
    uint8_t hb = (uint8_t)(lvl>>8);
    uint8_t lb = (uint8_t)lvl;
    uart_write_byte(hb); 
    uart_write_byte(lb);    // Enviar parte baja
       // Enviar parte alta

    
    uart_write_byte(0x00);  // CRC
    uart_write_byte(0x00);
}

void uart_send_humidity(uint16_t lvl){
    uart_write_byte(0xAA);  // Cabecera
    uart_write_byte(3);     // Enviar longitud del mensaje
    uart_write_byte(0x03);  // Comando
    
    uint8_t hb = (uint8_t)(lvl>>8); // Enviar parte alta
    uint8_t lb = (uint8_t)lvl;
    uart_write_byte(hb);    // Enviar parte alta
    uart_write_byte(lb);    // Enviar parte baja
    
    
    uart_write_byte(0x00);  // CRC
    uart_write_byte(0x00);
}

void uart_send_temperature(uint8_t lvl){
    uart_write_byte(0xAA);  // Cabecera
    uart_write_byte(2);     // Enviar longitud del mensaje
    uart_write_byte(0x06);  // Comando
    
    uart_write_byte(lvl);
    uart_write_byte(0);
    
    uart_write_byte(0x00);  // CRC
    uart_write_byte(0x00);
}




























