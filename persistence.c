#include <xc.h>
#include "persistence.h"

#define EEPROM_ADDR_MAGIC 0x00  // Byte de firma
#define EEPROM_ADDR_FAN   0x01
#define EEPROM_ADDR_R     0x02
#define EEPROM_ADDR_G     0x03
#define EEPROM_ADDR_B     0x04
#define EEPROM_ADDR_BRI   0x05

// Numero magico para saber si hemos grabado alguna vez en la memoria
#define MAGIC_NUMBER      0xA5 

// para leer un byte de una direccion
static uint8_t eeprom_read_byte(uint8_t addr) {
    EEADR = addr;
    EECON1bits.EEPGD = 0;
    EECON1bits.RD = 1;
    return EEDATA;
}

// para grabar el byte (con comprobacion para ver si ya tiene el valor)
static void eeprom_write_byte(uint8_t addr, uint8_t data) {
    if (eeprom_read_byte(addr) == data) {
        return;
    }

    // Esperar que finalice cualquier escritura anterior
    while(EECON1bits.WR);

    // Dirección y dato
    EEADR = addr;
    EEDATA = data;
    EECON1bits.EEPGD = 0; // Acceso a memoria
    EECON1bits.WREN = 1;  // Habilitar escritura

    // Sección Crítica, deshabilitar interrupciones globalmente
    uint8_t old_gie = INTCONbits.GIE; // Guardar estado actual
    INTCONbits.GIE = 0;

    // Secuencia de Seguridad Microchip
    EECON2 = 0x55;
    EECON2 = 0xAA;
    EECON1bits.WR = 1;    // Iniciar escritura

    // Restaurar interrupciones
    INTCONbits.GIE = old_gie;

    // Deshabilitar escritura y esperar
    EECON1bits.WREN = 0;
    while(EECON1bits.WR); // Esperar a que termine la escritura.
}

// leer la configuracion anterior
void get_lamp_conf(LampConf *conf) {
    // Verificar firma para ver si hemos grabado
    uint8_t magic = eeprom_read_byte(EEPROM_ADDR_MAGIC);

    if (magic == MAGIC_NUMBER) {
        // DATOS VALIDOS: Leer de EEPROM
        conf->fan_speed = eeprom_read_byte(EEPROM_ADDR_FAN);
        conf->r         = eeprom_read_byte(EEPROM_ADDR_R);
        conf->g         = eeprom_read_byte(EEPROM_ADDR_G);
        conf->b         = eeprom_read_byte(EEPROM_ADDR_B);
        conf->bri       = eeprom_read_byte(EEPROM_ADDR_BRI);
    } else {
        // Cargar Defaults
        conf->fan_speed = 0;   // Ventilador apagado
        conf->r         = 255; // Luz Blanca
        conf->g         = 255;
        conf->b         = 255;
        conf->bri       = 15;  // Brillo medio

        // Guardar estos defaults inmediatamente para la próxima vez
        set_lamp_conf(conf);
    }
}

void set_lamp_conf(const LampConf *conf) {
    // Guardar cada campo en su dirección
    eeprom_write_byte(EEPROM_ADDR_FAN, conf->fan_speed);
    eeprom_write_byte(EEPROM_ADDR_R,   conf->r);
    eeprom_write_byte(EEPROM_ADDR_G,   conf->g);
    eeprom_write_byte(EEPROM_ADDR_B,   conf->b);
    eeprom_write_byte(EEPROM_ADDR_BRI, conf->bri);

    // Marcar la EEPROM como valida 
    eeprom_write_byte(EEPROM_ADDR_MAGIC, MAGIC_NUMBER);
}

