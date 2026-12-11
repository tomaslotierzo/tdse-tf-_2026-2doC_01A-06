/*
 * Copyright (c) 2026 Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 */

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>

#include <string.h>

#include "scores.h"
#include "eeprom.h"

/********************** macros and definitions *******************************/
/* Imagen en EEPROM: [magic][qty][score0 (4B LE)]...[scoreN-1][crc8] */
#define SCORES_EE_ADDR		0x00u
#define SCORES_EE_MAGIC		0xA5u
#define SCORES_EE_HDR_SIZE	2u
#define SCORES_EE_IMG_SIZE	(SCORES_EE_HDR_SIZE + (4u * SCORES_TOP_QTY) + 1u)

_Static_assert(SCORES_EE_IMG_SIZE <= EEPROM_SIZE, "Tabla de puntajes no entra en la 24C02");

/********************** internal data declaration ****************************/
static uint32_t scores_table[SCORES_TOP_QTY];
static bool     b_eeprom_ok = true;

/********************** internal functions declaration ***********************/
/* CRC-8 (poly 0x07) para detectar EEPROM virgen (0xFF) o datos corruptos */
static uint8_t scores_crc8(const uint8_t *p_data, uint16_t len)
{
	uint8_t crc = 0;
	uint8_t bit;

	while (0 < len--)
	{
		crc ^= *p_data++;
		for (bit = 0; 8 > bit; bit++)
		{
			crc = (0 != (crc & 0x80u)) ? (uint8_t)((crc << 1) ^ 0x07u) : (uint8_t)(crc << 1);
		}
	}

	return crc;
}

static void scores_storage_load(void)
{
	uint8_t img[SCORES_EE_IMG_SIZE];
	uint8_t i, j;
	uint32_t value;

	for (i = 0; SCORES_TOP_QTY > i; i++)
	{
		scores_table[i] = 0;
	}

	if (false == eeprom_read(SCORES_EE_ADDR, img, SCORES_EE_IMG_SIZE))
	{
		b_eeprom_ok = false;	/* sin EEPROM: se sigue jugando con puntajes en RAM */
		return;
	}

	b_eeprom_ok = true;

	/* EEPROM virgen o contenido invalido: se arranca en cero (se escribe al 1er puntaje) */
	if ((SCORES_EE_MAGIC != img[0]) || (SCORES_TOP_QTY != img[1]) ||
		(img[SCORES_EE_IMG_SIZE - 1] != scores_crc8(img, SCORES_EE_IMG_SIZE - 1)))
	{
		return;
	}

	for (i = 0; SCORES_TOP_QTY > i; i++)
	{
		value = 0;
		for (j = 0; 4 > j; j++)
		{
			value |= ((uint32_t)img[SCORES_EE_HDR_SIZE + (4u * i) + j]) << (8u * j);
		}
		scores_table[i] = value;
	}
}

static void scores_storage_save(void)
{
	uint8_t img[SCORES_EE_IMG_SIZE];
	uint8_t i, j;

	img[0] = SCORES_EE_MAGIC;
	img[1] = SCORES_TOP_QTY;

	for (i = 0; SCORES_TOP_QTY > i; i++)
	{
		for (j = 0; 4 > j; j++)
		{
			img[SCORES_EE_HDR_SIZE + (4u * i) + j] = (uint8_t)(scores_table[i] >> (8u * j));
		}
	}

	img[SCORES_EE_IMG_SIZE - 1] = scores_crc8(img, SCORES_EE_IMG_SIZE - 1);

	/* eeprom_update solo escribe las paginas que cambiaron */
	b_eeprom_ok = eeprom_update(SCORES_EE_ADDR, img, SCORES_EE_IMG_SIZE);
}

/********************** external functions definition ************************/
bool scores_eeprom_ok(void)
{
	return b_eeprom_ok;
}

void scores_init(void)
{
	scores_storage_load();
}

uint32_t scores_get(uint8_t rank)
{
	if (SCORES_TOP_QTY > rank)
	{
		return scores_table[rank];
	}

	return 0;
}

uint32_t scores_get_record(void)
{
	return scores_table[0];
}

bool scores_add(uint32_t score)
{
	uint8_t pos;
	bool b_new_record;

	/* Un puntaje nulo o que no alcanza para el top no se guarda */
	if ((0 == score) || (score <= scores_table[SCORES_TOP_QTY - 1]))
	{
		return false;
	}

	b_new_record = (score > scores_table[0]);

	/* Inserta ordenado: los empates quedan detras de los ya guardados */
	pos = SCORES_TOP_QTY - 1;
	while ((0 < pos) && (score > scores_table[pos - 1]))
	{
		scores_table[pos] = scores_table[pos - 1];
		pos--;
	}
	scores_table[pos] = score;

	scores_storage_save();

	return b_new_record;
}

void scores_clear(void)
{
	uint8_t i;

	for (i = 0; SCORES_TOP_QTY > i; i++)
	{
		scores_table[i] = 0;
	}

	scores_storage_save();
}

/********************** end of file ******************************************/
