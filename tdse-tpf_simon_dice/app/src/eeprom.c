/********************** inclusions *******************************************/
#include <string.h>

#include "main.h"
#include "eeprom.h"

/********************** internal data declaration ****************************/
extern I2C_HandleTypeDef hi2c1;		/* generado por CubeMX (main.c) */

/********************** internal functions declaration ***********************/
static bool eeprom_wait_ready(void);

/********************** internal functions definition ************************/
/* ACK polling: mientras la EEPROM esta escribiendo internamente no responde */
static bool eeprom_wait_ready(void)
{
	uint32_t t0 = HAL_GetTick();

	while (HAL_OK != HAL_I2C_IsDeviceReady(&hi2c1, EEPROM_I2C_ADDR, 1, 2))
	{
		if (EEPROM_WRITE_TIMEOUT_MS < (HAL_GetTick() - t0))
		{
			return false;
		}
	}

	return true;
}

/********************** external functions definition ************************/
bool eeprom_read(uint8_t addr, uint8_t *p_data, uint16_t len)
{
	if ((NULL == p_data) || (0 == len) || (EEPROM_SIZE < ((uint16_t)addr + len)))
	{
		return false;
	}

	return (HAL_OK == HAL_I2C_Mem_Read(&hi2c1, EEPROM_I2C_ADDR, addr,
			I2C_MEMADD_SIZE_8BIT, p_data, len, EEPROM_I2C_TIMEOUT_MS));
}

bool eeprom_write(uint8_t addr, const uint8_t *p_data, uint16_t len)
{
	uint16_t chunk;

	if ((NULL == p_data) || (0 == len) || (EEPROM_SIZE < ((uint16_t)addr + len)))
	{
		return false;
	}

	while (0 < len)
	{
		/* Una escritura no puede cruzar el limite de pagina (si no, da la vuelta) */
		chunk = (uint16_t)(EEPROM_PAGE_SIZE - (addr % EEPROM_PAGE_SIZE));
		if (chunk > len)
		{
			chunk = len;
		}

		if (HAL_OK != HAL_I2C_Mem_Write(&hi2c1, EEPROM_I2C_ADDR, addr,
				I2C_MEMADD_SIZE_8BIT, (uint8_t *)p_data, chunk, EEPROM_I2C_TIMEOUT_MS))
		{
			return false;
		}

		if (false == eeprom_wait_ready())
		{
			return false;
		}

		addr   = (uint8_t)(addr + chunk);
		p_data += chunk;
		len    = (uint16_t)(len - chunk);
	}

	return true;
}

bool eeprom_update(uint8_t addr, const uint8_t *p_data, uint16_t len)
{
	uint8_t  current[EEPROM_PAGE_SIZE];
	uint16_t chunk;

	if ((NULL == p_data) || (0 == len) || (EEPROM_SIZE < ((uint16_t)addr + len)))
	{
		return false;
	}

	while (0 < len)
	{
		chunk = (uint16_t)(EEPROM_PAGE_SIZE - (addr % EEPROM_PAGE_SIZE));
		if (chunk > len)
		{
			chunk = len;
		}

		if (false == eeprom_read(addr, current, chunk))
		{
			return false;
		}

		if (0 != memcmp(current, p_data, chunk))
		{
			if (false == eeprom_write(addr, p_data, chunk))
			{
				return false;
			}
		}

		addr   = (uint8_t)(addr + chunk);
		p_data += chunk;
		len    = (uint16_t)(len - chunk);
	}

	return true;
}

/********************** end of file ******************************************/
