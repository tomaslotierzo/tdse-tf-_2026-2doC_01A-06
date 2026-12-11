/********************** eeprom.h *********************************************/
/* Driver de la EEPROM I2C 24C02 (256 bytes, paginas de 8 bytes)            */

#ifndef EEPROM_H_
#define EEPROM_H_

#include <stdint.h>
#include <stdbool.h>

/********************** macros and definitions *******************************/
/* A0..A2 a GND -> direccion 7 bits 0x50 (HAL usa 8 bits: 0x50 << 1 = 0xA0) */
#ifndef EEPROM_I2C_ADDR
#define EEPROM_I2C_ADDR			(0x50u << 1)
#endif

#define EEPROM_SIZE				256u	/* 24C02: 2 Kbit = 256 bytes      */
#define EEPROM_PAGE_SIZE		8u		/* 24C02: pagina de 8 bytes       */

#define EEPROM_I2C_TIMEOUT_MS	20ul	/* timeout de cada transferencia  */
#define EEPROM_WRITE_TIMEOUT_MS	15ul	/* tWR max = 5 mS (con margen)    */

/********************** external functions declaration ***********************/
/* Lee len bytes desde addr. true = OK */
bool eeprom_read(uint8_t addr, uint8_t *p_data, uint16_t len);

/* Escribe len bytes desde addr (parte por paginas y espera el ciclo de escritura) */
bool eeprom_write(uint8_t addr, const uint8_t *p_data, uint16_t len);

/* Igual que eeprom_write pero solo escribe los trozos que cambian (menos desgaste) */
bool eeprom_update(uint8_t addr, const uint8_t *p_data, uint16_t len);

#endif /* EEPROM_H_ */
/********************** end of file ******************************************/
