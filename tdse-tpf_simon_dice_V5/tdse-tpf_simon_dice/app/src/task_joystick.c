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
/* Project includes */
#include "main.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_system_attribute.h"
#include "task_system_interface.h"
#include "task_joystick_attribute.h"

/********************** macros and definitions *******************************/
/* Umbrales del ADC de 12 bits (reposo ~2048). Entrar a una zona exige pasar   */
/* el umbral "ON"; salir de ella exige volver del umbral "OFF" (histeresis).   */
#define JOY_ADC_MAX			4095u
#define JOY_RIGHT_ON		3000u
#define JOY_RIGHT_OFF		2600u
#define JOY_LEFT_ON			1100u
#define JOY_LEFT_OFF		1500u

#define DEL_JOY_DEBOUNCE	30ul	/* tiempo que debe sostenerse una zona para confirmarla [mS] */

/********************** internal data declaration ****************************/
extern ADC_HandleTypeDef hadc1;		/* generado por CubeMX (main.c) */

task_joystick_dta_t task_joystick_dta;

/********************** internal functions declaration ***********************/
static task_joystick_zone_t task_joystick_classify(uint16_t raw, task_joystick_zone_t zone);

/********************** internal data definition *****************************/
const char *p_task_joystick 	= "Task Joystick (X axis, ADC1_IN1)";
const char *p_task_joystick_ 	= "Non-Blocking Code";
const char *p_task_joystick__ 	= "(Update by Time Code, period = 1mS)";

/********************** external data declaration ****************************/

/********************** internal functions definition ************************/
static task_joystick_zone_t task_joystick_classify(uint16_t raw, task_joystick_zone_t zone)
{
	switch (zone)
	{
		case JOY_ZONE_RIGHT:

			return (JOY_RIGHT_OFF > raw) ? JOY_ZONE_CENTER : JOY_ZONE_RIGHT;

		case JOY_ZONE_LEFT:

			return (JOY_LEFT_OFF < raw) ? JOY_ZONE_CENTER : JOY_ZONE_LEFT;

		case JOY_ZONE_CENTER:
		default:

			if (JOY_RIGHT_ON < raw)
			{
				return JOY_ZONE_RIGHT;
			}

			if (JOY_LEFT_ON > raw)
			{
				return JOY_ZONE_LEFT;
			}

			return JOY_ZONE_CENTER;
	}
}

/********************** external functions definition ************************/
void task_joystick_init(void *parameters)
{
	task_joystick_dta_t *p_task_joystick_dta = &task_joystick_dta;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_joystick_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_joystick), p_task_joystick);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_joystick), p_task_joystick_);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_joystick), p_task_joystick__);

	/* ADC1 en modo continuo: se calibra, se arranca una sola vez y despues  */
	/* solo se lee el ultimo resultado (no bloquea).                         */
	if (HAL_OK != HAL_ADCEx_Calibration_Start(&hadc1))
	{
		Error_Handler();
	}

	if (HAL_OK != HAL_ADC_Start(&hadc1))
	{
		Error_Handler();
	}

	/* Espera la primera conversion para no arrancar con un valor nulo */
	(void)HAL_ADC_PollForConversion(&hadc1, 10);

	p_task_joystick_dta->tick = DEL_JOY_DEBOUNCE;
	p_task_joystick_dta->raw = (uint16_t)HAL_ADC_GetValue(&hadc1);
	p_task_joystick_dta->zone = JOY_ZONE_CENTER;
	p_task_joystick_dta->candidate = JOY_ZONE_CENTER;
}

void task_joystick_update(void *parameters)
{
	task_joystick_dta_t *p_task_joystick_dta = &task_joystick_dta;
	task_joystick_zone_t candidate;
	uint16_t raw;

	raw = (uint16_t)HAL_ADC_GetValue(&hadc1);

#if (1 == JOY_X_INVERTED)
	raw = (uint16_t)(JOY_ADC_MAX - raw);
#endif

	p_task_joystick_dta->raw = raw;

	candidate = task_joystick_classify(raw, p_task_joystick_dta->zone);

	if (candidate == p_task_joystick_dta->zone)
	{
		/* Sin cambios: se rearma el antirrebote */
		p_task_joystick_dta->candidate = candidate;
		p_task_joystick_dta->tick = DEL_JOY_DEBOUNCE;
		return;
	}

	if (candidate != p_task_joystick_dta->candidate)
	{
		/* Zona nueva: reinicia la confirmacion */
		p_task_joystick_dta->candidate = candidate;
		p_task_joystick_dta->tick = DEL_JOY_DEBOUNCE;
	}

	if (0 < p_task_joystick_dta->tick)
	{
		p_task_joystick_dta->tick--;
	}

	if (0 == p_task_joystick_dta->tick)
	{
		/* Zona confirmada: solo se informa la entrada a izquierda/derecha (flanco) */
		p_task_joystick_dta->zone = candidate;
		p_task_joystick_dta->tick = DEL_JOY_DEBOUNCE;

		if (JOY_ZONE_RIGHT == candidate)
		{
			put_event_task_system(EV_SYS_JOY_RIGHT);
		}
		else if (JOY_ZONE_LEFT == candidate)
		{
			put_event_task_system(EV_SYS_JOY_LEFT);
		}
	}
}

/********************** end of file ******************************************/
