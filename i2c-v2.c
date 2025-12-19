// General routines for i2c comunications

#define i2c_ack 1
#define i2c_nack 0

#include <xc.h>

// --- NUEVA FUNCIÓN DE INICIALIZACIÓN ---
void i2c_init(void)
{
    // 1. Configuración de Pines (PIC16F886: RC3=SCL, RC4=SDA)
    // El módulo MSSP requiere que estos pines se configuren como ENTRADAS
    TRISCbits.TRISC3 = 1;
    TRISCbits.TRISC4 = 1;

    // 2. Configuración del Módulo MSSP
    SSPCONbits.SSPM = 0b1000; // I2C Master mode, clock = Fosc/(4 * (SSPADD+1))
    SSPCONbits.SSPEN = 1;     // Habilitar pines I2C y el módulo
    
    // 3. Configuración de Velocidad (Baud Rate)
    // Fosc = 20 MHz, F_i2c = 100 kHz
    // Formula: (Fosc / (4 * F_i2c)) - 1
    // (20000000 / (4 * 100000)) - 1 = 50 - 1 = 49
    SSPADD = 49;
    
    // 4. Control de Slew Rate
    SSPSTATbits.SMP = 1;
    SSPSTATbits.CKE = 0;// Deshabilitar Slew Rate (Para 100kHz Standard Speed)
}

void wait_MSSP(void)
{
    while(!PIR1bits.SSPIF);
    
    PIR1bits.SSPIF = 0;
    return;
}

void i2c_start(void)
{
    SSPCON2bits.SEN = 1;
    wait_MSSP(); //Wait to complete
    return;
}

void i2c_stop(void)
{
    SSPCON2bits.PEN = 1;
    wait_MSSP(); //Wait to complete
    return;
}

void i2c_rstart(void)
{
    SSPCON2bits.RSEN = 1;
    wait_MSSP(); //Wait to complete
    return;
}

unsigned char i2c_write(unsigned char I2C_data)
{
    SSPBUF = I2C_data;
    wait_MSSP(); //Wait to complete
    return((unsigned char)!SSPCON2bits.ACKSTAT);  //Returns 1 if byte is acknowledge
}

// master_ack = 1 => acknowledge. master_ack = 0 => not acknowledge
// Master must start (or restart) comunications first and send 
// address with the lower bit set.
unsigned char i2c_read(char master_ack)
{
    unsigned char I2C_data;
    
    SSPCON2bits.RCEN = 1;
    wait_MSSP(); // Wait for data
    
    I2C_data = SSPBUF; // It is necessary to read the buffer for SCL progress
    
    if(master_ack)
        SSPCON2bits.ACKDT = 0;
    else
        SSPCON2bits.ACKDT = 1;
    
    SSPCON2bits.ACKEN = 1;
    wait_MSSP();
    return(I2C_data);
}