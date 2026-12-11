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

#include <stdlib.h>
#include <stdio.h>

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "scores.h"
#include "task_actuator_attribute.h"
#include "task_actuator_interface.h"
#include "task_system_attribute.h"
#include "task_system_interface.h"
#include "task_display_attribute.h"
#include "task_display_interface.h"

/* Includes Agregados */
#include "task_buzzer_interface.h"

/********************** macros and definitions *******************************/
#define DEL_SYS_MIN			0ul
#define DEL_SYS_MED			250ul

/* Tiempos de la secuencia segun dificultad [mS] */
#define DEL_SYS_COLOR_ON_EASY		1000ul	/* LED encendido */
#define DEL_SYS_COLOR_OFF_EASY		500ul	/* pausa entre colores */
#define DEL_SYS_COLOR_ON_HARD		400ul
#define DEL_SYS_COLOR_OFF_HARD		200ul

#define DEL_SYS_PAUSA_NIVEL			1000ul	/* pausa antes de mostrar la secuencia */
#define DEL_SYS_LEER_ESPERA			10000ul	/* tiempo maximo para ingresar cada color */

/* Tiempos del menu [mS] */
#define DEL_SYS_WELCOME_TIME		2000ul	/* mensaje de bienvenida */
#define DEL_SYS_FIN_MSG				3000ul	/* mensaje de fin de partida */

#define TAMANO_LISTA 30

/* Eventos del diagrama de estados del menu y su pulsador fisico */
#define EV_MENU_NEXT	EV_SYS_JOY_RIGHT		/* joystick a la derecha */
#define EV_MENU_BACK	EV_SYS_JOY_LEFT			/* joystick a la izquierda */
#define EV_MENU_ENTER	EV_SYS_GREEN_OFF		/* pulsador "OK" = boton verde (al soltar) */
#define EV_MENU_ESC		EV_SYS_JOY_SW_OFF		/* pulsador del joystick (al soltar) */

/* Modes to excite Task System */
typedef enum task_system_mode {SET_UP, NORMAL, MODE_QTY} task_system_mode_t;

#define SYSTEM_DTA_QTY	MODE_QTY

/********************** internal data declaration ****************************/
task_system_dta_t task_system_dta_list[SYSTEM_DTA_QTY];

/********************** internal functions declaration ***********************/
void task_system_setup_statechart(void);
void task_system_normal_statechart(void);

void task_system_set_mode(task_system_mode_t);

void generar_aleatorios(uint8_t *lista, uint16_t tamano);

static bool task_system_take_event(task_system_dta_t *p_dta, task_system_ev_t *p_ev);
static void task_system_flush_events(task_system_dta_t *p_dta);
static void task_system_leds_off(void);
static uint32_t task_system_get_score(const task_system_dta_t *p_dta);
static void task_system_end_game(task_system_dta_t *p_dta, task_system_st_t end_state);
static void task_system_print_nav(const char *text, bool b_left, bool b_right);
static void task_system_draw_play(const task_system_dta_t *p_dta);
static void task_system_draw_saved(uint8_t rank);
static void task_system_refresh_display(task_system_dta_t *p_dta);

/********************** internal data definition *****************************/
const char *p_task_system 		= "Task System (System Statechart)";
const char *p_task_system_ 		= "Non-Blocking Code";
const char *p_task_system__ 	= "(Update by Time Code, period = 1mS)";

/********************** external data declaration ****************************/
task_system_mode_t g_task_system_mode;

/********************** internal functions definition ************************/
/* Devuelve true (y el evento) si hay uno pendiente; lo consume */
static bool task_system_take_event(task_system_dta_t *p_dta, task_system_ev_t *p_ev)
{
	if (true == p_dta->flag)
	{
		p_dta->flag = false;
		*p_ev = p_dta->event;
		return true;
	}

	return false;
}

/* Descarta todos los eventos pendientes (cola y evento ya leido) */
static void task_system_flush_events(task_system_dta_t *p_dta)
{
	p_dta->flag = false;

	while (true == any_event_task_system())
	{
		(void)get_event_task_system();
	}
}

static void task_system_leds_off(void)
{
	put_event_task_actuator(EV_LED_OFF, ID_LED_GREEN);
	put_event_task_actuator(EV_LED_OFF, ID_LED_RED);
	put_event_task_actuator(EV_LED_OFF, ID_LED_YELLOW);
	put_event_task_actuator(EV_LED_OFF, ID_LED_BLUE);
}

/* Cada nivel completado suma SCORE_PER_LEVEL puntos (nivel_actual es el que se esta jugando) */
static uint32_t task_system_get_score(const task_system_dta_t *p_dta)
{
	if (0 == p_dta->nivel_actual)
	{
		return 0;
	}

	return (uint32_t)(p_dta->nivel_actual - 1) * SCORE_PER_LEVEL;
}

/* Fin de partida: guarda el puntaje y muestra el mensaje final */
static void task_system_end_game(task_system_dta_t *p_dta, task_system_st_t end_state)
{
	p_dta->puntaje = task_system_get_score(p_dta);
	p_dta->nuevo_record = scores_add(p_dta->puntaje);

	task_system_leds_off();

	p_dta->tick = DEL_SYS_FIN_MSG;
	p_dta->state = end_state;
}

/* Segunda linea del LCD: texto de ayuda con flechas de navegacion en los bordes */
static void task_system_print_nav(const char *text, bool b_left, bool b_right)
{
	char line[COLUMNS + 1];

	snprintf(line, sizeof(line), "%c%-14.14s%c",
			 (true == b_left) ? '<' : ' ', text, (true == b_right) ? '>' : ' ');

	put_event_task_display(1, 0, line);
}

static void task_system_draw_play(const task_system_dta_t *p_dta)
{
	char line[COLUMNS + 1];

	snprintf(line, sizeof(line), "Nivel %2u %-7s",
			 (unsigned int)(p_dta->nivel_actual % 100u),
			 (DIF_HARD == p_dta->dificultad) ? "Dificil" : "Facil");
	put_event_task_display(0, 0, line);

	snprintf(line, sizeof(line), "Puntaje: %4lu   ", (unsigned long)task_system_get_score(p_dta));
	put_event_task_display(1, 0, line);
}

static void task_system_draw_saved(uint8_t rank)
{
	char line[COLUMNS + 1];
	char value[16];
	uint32_t score = scores_get(rank);

	if (0 == score)
	{
		snprintf(value, sizeof(value), "  --");
	}
	else
	{
		snprintf(value, sizeof(value), "%4lu", (unsigned long)score);
	}

	put_event_task_display(0, 0, "Mejores puntajes");

	snprintf(line, sizeof(line), "%c %u) %s pts  %c",
			 (0 < rank) ? '<' : ' ',
			 (unsigned int)(rank + 1),
			 value,
			 ((SCORES_TOP_QTY - 1) > rank) ? '>' : ' ');
	put_event_task_display(1, 0, line);
}

/* Redibuja el LCD solo cuando cambia el estado o el nivel */
static void task_system_refresh_display(task_system_dta_t *p_dta)
{
	char line[COLUMNS + 1];

	if ((p_dta->state == p_dta->state_prev) && (p_dta->nivel_actual == p_dta->nivel_prev))
	{
		return;
	}

	p_dta->state_prev = p_dta->state;
	p_dta->nivel_prev = p_dta->nivel_actual;

	switch (p_dta->state)
	{
		case ST_SYS_WELCOME:

			put_event_task_display(0, 0, "   SIMON  DICE  ");
			put_event_task_display(1, 0, "  Bienvenido!   ");

			break;

		case ST_SYS_DIFFICULT:

			put_event_task_display(0, 0, "Menu: Dificultad");
			task_system_print_nav("OK: Elegir", false, true);

			break;

		case ST_SYS_EASY:

			put_event_task_display(0, 0, "Elegi dificultad");
			put_event_task_display(1, 0, "[Facil]  Dificil");

			break;

		case ST_SYS_HARD:

			put_event_task_display(0, 0, "Elegi dificultad");
			put_event_task_display(1, 0, " Facil [Dificil]");

			break;

		case ST_SYS_RECORD:

			snprintf(line, sizeof(line), "Record: %4lu pts", (unsigned long)scores_get_record());
			put_event_task_display(0, 0, line);
			task_system_print_nav("OK: Borrar", true, true);

			break;

		case ST_SYS_ERASED:

			put_event_task_display(0, 0, "Borrar puntajes?");
			put_event_task_display(1, 0, "OK=Si     ESC=No");

			break;

		case ST_SYS_HISTORY:

			put_event_task_display(0, 0, "Menu: Puntajes  ");
			task_system_print_nav("OK: Ver top 3", true, false);

			break;

		case ST_SYS_SAVED_1:

			task_system_draw_saved(0);

			break;

		case ST_SYS_SAVED_2:

			task_system_draw_saved(1);

			break;

		case ST_SYS_SAVED_3:

			task_system_draw_saved(2);

			break;

		case ST_SYS_START:
		case ST_SYS_MOSTRAR_SEC:
		case ST_SYS_TEMP_COLOR:
		case ST_SYS_LEER_SEC:

			/* Mientras se juega: nivel y puntaje actual */
			task_system_draw_play(p_dta);

			break;

		case ST_SYS_WIN:

			put_event_task_display(0, 0, "   GANASTE!!!   ");
			snprintf(line, sizeof(line), "Puntaje: %4lu   ", (unsigned long)p_dta->puntaje);
			put_event_task_display(1, 0, line);

			break;

		case ST_SYS_GAME_OVER:

			if (true == p_dta->nuevo_record)
			{
				put_event_task_display(0, 0, "NUEVO RECORD!   ");
			}
			else
			{
				put_event_task_display(0, 0, "   GAME  OVER   ");
			}
			snprintf(line, sizeof(line), "Puntaje: %4lu   ", (unsigned long)p_dta->puntaje);
			put_event_task_display(1, 0, line);

			break;

		default:

			break;
	}
}

/********************** external functions definition ************************/

/* Función para generar los 30 números aleatorios entre 0 y 3 --------*/
void generar_aleatorios(uint8_t *lista, uint16_t tamano)
{
	uint16_t i;

	for (i = 0; i < tamano; i++)
	{
		/* rand() % 4 genera valores: 0, 1, 2 o 3 */
		lista[i] = rand() % 4;
	}
}

void task_system_init(void *parameters)
{
	uint32_t index;
	task_system_dta_t 	*p_task_system_dta;
	task_system_st_t	state;
	task_system_ev_t	event;
	bool b_event;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_system_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system_);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system__);

	init_event_task_system();

	scores_init();

	task_system_set_mode(SET_UP);

	for (index = 0; SYSTEM_DTA_QTY > index; index++)
	{
		/* Update Task System Data Pointer */
		p_task_system_dta = &task_system_dta_list[index];

		/* Init & Print out: Task execution FSM */
		state = (SET_UP == index) ? ST_SYS_WELCOME : ST_SYS_START;
		p_task_system_dta->state = state;

		event = EV_SYS_GREEN;
		p_task_system_dta->event = event;

		b_event = false;
		p_task_system_dta->flag = b_event;

		p_task_system_dta->tick = 0;
		p_task_system_dta->nivel_actual = 0;
		p_task_system_dta->nivel_prev = 0;
		p_task_system_dta->state_prev = ST_SYS_QTY;		/* fuerza el primer dibujo */
		p_task_system_dta->dificultad = DIF_EASY;
		p_task_system_dta->tiempo_color_on = DEL_SYS_COLOR_ON_EASY;
		p_task_system_dta->tiempo_color_off = DEL_SYS_COLOR_OFF_EASY;
		p_task_system_dta->puntaje = 0;
		p_task_system_dta->nuevo_record = false;

		LOGGER_INFO(" ");
		LOGGER_INFO("   %s = %lu   %s = %lu   %s = %s",
					GET_NAME(state), (uint32_t)state,
					GET_NAME(event), (uint32_t)event,
					GET_NAME(b_event), (b_event ? "true" : "false"));
	}

	/* Transición inicial según diagrama (punto negro al primer estado) */
	task_system_leds_off();

	/* Estado inicial de Buzzer */
	put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GREEN);

	task_system_set_mode(SET_UP);
}

void task_system_update(void *parameters)
{
	/* Run Task Statechart */
	switch (g_task_system_mode)
	{
		case SET_UP:

			task_system_setup_statechart();

			break;

		case NORMAL:

			task_system_normal_statechart();

			break;

		default:

			task_system_set_mode(SET_UP);

			break;
	}
}

/* ------------------------------------------------------------------------- */
/* MODO SET_UP: Bienvenida, menú de dificultad y gestión de puntajes EEPROM  */
/* ------------------------------------------------------------------------- */
void task_system_setup_statechart(void)
{
	task_system_dta_t *p_task_system_dta;
	task_system_ev_t ev;

	/* Update Task System Data Pointer */
	p_task_system_dta = &task_system_dta_list[SET_UP];

	if (true == any_event_task_system())
	{
		p_task_system_dta->flag = true;
		p_task_system_dta->event = get_event_task_system();
	}

	switch (p_task_system_dta->state)
	{
		case ST_SYS_WELCOME:
			{
				/* Durante la bienvenida se ignoran los eventos */
				p_task_system_dta->flag = false;

				p_task_system_dta->tick++;

				if (p_task_system_dta->tick >= DEL_SYS_WELCOME_TIME)
				{
					p_task_system_dta->tick = 0;
					p_task_system_dta->state = ST_SYS_DIFFICULT;
				}
			}
			break;

		case ST_SYS_DIFFICULT:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_NEXT == ev)
					{
						p_task_system_dta->state = ST_SYS_RECORD;
					}
					else if (EV_MENU_ENTER == ev)
					{
						p_task_system_dta->state = ST_SYS_EASY;
					}
				}
			}
			break;

		case ST_SYS_EASY:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_NEXT == ev)
					{
						p_task_system_dta->state = ST_SYS_HARD;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_DIFFICULT;
					}
					else if (EV_MENU_ENTER == ev)
					{
						/* Transición de SET_UP a NORMAL en modo Fácil */
						task_system_dta_list[NORMAL].dificultad = DIF_EASY;
						task_system_dta_list[NORMAL].state = ST_SYS_START;
						task_system_dta_list[NORMAL].state_prev = ST_SYS_QTY;
						task_system_set_mode(NORMAL);
					}
				}
			}
			break;

		case ST_SYS_HARD:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_BACK == ev)
					{
						p_task_system_dta->state = ST_SYS_EASY;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_DIFFICULT;
					}
					else if (EV_MENU_ENTER == ev)
					{
						/* Transición de SET_UP a NORMAL en modo Difícil */
						task_system_dta_list[NORMAL].dificultad = DIF_HARD;
						task_system_dta_list[NORMAL].state = ST_SYS_START;
						task_system_dta_list[NORMAL].state_prev = ST_SYS_QTY;
						task_system_set_mode(NORMAL);
					}
				}
			}
			break;

		case ST_SYS_RECORD:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_NEXT == ev)
					{
						p_task_system_dta->state = ST_SYS_HISTORY;
					}
					else if (EV_MENU_BACK == ev)
					{
						p_task_system_dta->state = ST_SYS_DIFFICULT;
					}
					else if (EV_MENU_ENTER == ev)
					{
						p_task_system_dta->state = ST_SYS_ERASED;
					}
				}
			}
			break;

		case ST_SYS_ERASED:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_ENTER == ev)
					{
						/* record = 0 (borra la tabla de mejores puntajes) */
						scores_clear();
						p_task_system_dta->state = ST_SYS_RECORD;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_RECORD;
					}
				}
			}
			break;

		case ST_SYS_HISTORY:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_BACK == ev)
					{
						p_task_system_dta->state = ST_SYS_RECORD;
					}
					else if (EV_MENU_ENTER == ev)
					{
						p_task_system_dta->state = ST_SYS_SAVED_1;
					}
				}
			}
			break;

		case ST_SYS_SAVED_1:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_NEXT == ev)
					{
						p_task_system_dta->state = ST_SYS_SAVED_2;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_HISTORY;
					}
				}
			}
			break;

		case ST_SYS_SAVED_2:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_NEXT == ev)
					{
						p_task_system_dta->state = ST_SYS_SAVED_3;
					}
					else if (EV_MENU_BACK == ev)
					{
						p_task_system_dta->state = ST_SYS_SAVED_1;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_HISTORY;
					}
				}
			}
			break;

		case ST_SYS_SAVED_3:
			{
				if (true == task_system_take_event(p_task_system_dta, &ev))
				{
					if (EV_MENU_BACK == ev)
					{
						p_task_system_dta->state = ST_SYS_SAVED_2;
					}
					else if (EV_MENU_ESC == ev)
					{
						p_task_system_dta->state = ST_SYS_HISTORY;
					}
				}
			}
			break;

		default:

			task_system_leds_off();
			put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GREEN);

			p_task_system_dta->state = ST_SYS_WELCOME;
			p_task_system_dta->tick = 0;
			p_task_system_dta->flag = false;

			break;
	}

	/* Actualiza el LCD solo si seguimos en SET_UP */
	if (SET_UP == g_task_system_mode)
	{
		task_system_refresh_display(p_task_system_dta);
	}
}

/* ------------------------------------------------------------------------- */
/* MODO NORMAL: Ejecución de la partida de Simón Dice                        */
/* ------------------------------------------------------------------------- */
void task_system_normal_statechart(void)
{
	task_system_dta_t *p_task_system_dta;

	/* Update Task System Data Pointer */
	p_task_system_dta = &task_system_dta_list[NORMAL];

	if (true == any_event_task_system())
	{
		p_task_system_dta->flag = true;
		p_task_system_dta->event = get_event_task_system();
	}

	switch (p_task_system_dta->state)
	{
		case ST_SYS_START:
			{
				/* Tiempos de la secuencia segun la dificultad elegida en el menu */
				if (DIF_HARD == p_task_system_dta->dificultad)
				{
					p_task_system_dta->tiempo_color_on = DEL_SYS_COLOR_ON_HARD;
					p_task_system_dta->tiempo_color_off = DEL_SYS_COLOR_OFF_HARD;
				}
				else
				{
					p_task_system_dta->tiempo_color_on = DEL_SYS_COLOR_ON_EASY;
					p_task_system_dta->tiempo_color_off = DEL_SYS_COLOR_OFF_EASY;
				}

				/* Generación de arreglo de 30 elementos al inicio del juego */
				srand(HAL_GetTick());
				generar_aleatorios(p_task_system_dta->lista_colores, TAMANO_LISTA);

				p_task_system_dta->nivel_actual = 1;
				p_task_system_dta->nuevo_record = false;
				p_task_system_dta->mostrar_sec = true;

				/* Pausa antes del primer color; descarta lo que quedo del menu */
				p_task_system_dta->tick = DEL_SYS_PAUSA_NIVEL;
				task_system_leds_off();
				task_system_flush_events(p_task_system_dta);

				p_task_system_dta->state = ST_SYS_MOSTRAR_SEC;
			}
			break;

		case ST_SYS_MOSTRAR_SEC:
			{
				if (p_task_system_dta->nivel_actual > TAMANO_LISTA)
				{
					/* WIN */
					task_system_end_game(p_task_system_dta, ST_SYS_WIN);
					break;
				}
				else if (p_task_system_dta->mostrar_sec == true)
				{
					p_task_system_dta->mostrar_sec = false;
					p_task_system_dta->color_mostrado = 0;
				}

				if (p_task_system_dta->nivel_actual > p_task_system_dta->color_mostrado)
				{
					if (p_task_system_dta->tick > 0)
					{
						p_task_system_dta->tick--;
					}
					else
					{
						switch (p_task_system_dta->lista_colores[p_task_system_dta->color_mostrado])
						{
							case 0:
								p_task_system_dta->id_color_mostrado = 0;
								put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_GREEN);
								break;
							case 1:
								p_task_system_dta->id_color_mostrado = 1;
								put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_RED);
								break;
							case 2:
								p_task_system_dta->id_color_mostrado = 2;
								put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_YELLOW);
								break;
							case 3:
								p_task_system_dta->id_color_mostrado = 3;
								put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_BLUE);
								break;
						}

						put_event_task_actuator(EV_LED_ON, p_task_system_dta->id_color_mostrado);
						p_task_system_dta->state = ST_SYS_TEMP_COLOR;
						p_task_system_dta->tick = p_task_system_dta->tiempo_color_on;
					}
				}
				else
				{
					/* Termino la secuencia: se descartan las pulsaciones hechas mientras se mostraba */
					task_system_flush_events(p_task_system_dta);

					p_task_system_dta->nivel_leido = 0;
					p_task_system_dta->state = ST_SYS_LEER_SEC;

					p_task_system_dta->color_leido = 4;
					p_task_system_dta->leer_color = true;
					p_task_system_dta->tick = DEL_SYS_LEER_ESPERA;
				}
			}
			break;

		case ST_SYS_TEMP_COLOR:
			{
				if (p_task_system_dta->tick > 0)
				{
					p_task_system_dta->tick--;
				}
				else
				{
					put_event_task_actuator(EV_LED_OFF, p_task_system_dta->id_color_mostrado);

					/* BUZZER (PA0 o PB0) */
					put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GREEN);

					p_task_system_dta->color_mostrado++;
					p_task_system_dta->state = ST_SYS_MOSTRAR_SEC;
					p_task_system_dta->tick = p_task_system_dta->tiempo_color_off;
				}
			}
			break;

		case ST_SYS_LEER_SEC:
			{
				if (p_task_system_dta->tick > 0)
				{
					p_task_system_dta->tick--;

					/* Relación entre cada BOTON y su LED */
					if ((true == p_task_system_dta->flag) && (EV_SYS_GREEN == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_ON, ID_LED_GREEN);
						put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_GREEN);
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_GREEN_OFF == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_OFF, ID_LED_GREEN);
						put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GREEN);

						p_task_system_dta->color_leido = 0;
						p_task_system_dta->leer_color = false;
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_RED == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_ON, ID_LED_RED);
						put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_RED);
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_RED_OFF == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_OFF, ID_LED_RED);
						put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_RED);

						p_task_system_dta->color_leido = 1;
						p_task_system_dta->leer_color = false;
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_YELLOW == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_ON, ID_LED_YELLOW);
						put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_YELLOW);
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_YELLOW_OFF == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_OFF, ID_LED_YELLOW);
						put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_YELLOW);

						p_task_system_dta->color_leido = 2;
						p_task_system_dta->leer_color = false;
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_BLUE == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_ON, ID_LED_BLUE);
						put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_BLUE);
					}
					else if ((true == p_task_system_dta->flag) && (EV_SYS_BLUE_OFF == p_task_system_dta->event))
					{
						p_task_system_dta->flag = false;
						put_event_task_actuator(EV_LED_OFF, ID_LED_BLUE);
						put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_BLUE);

						p_task_system_dta->color_leido = 3;
						p_task_system_dta->leer_color = false;
					}
					else
					{
						/* Evento que no es de los 4 botones de juego (ej. joystick): se descarta */
						p_task_system_dta->flag = false;
					}

					/* Detectar si el color introducido esta bien */
					if (p_task_system_dta->leer_color == false && p_task_system_dta->color_leido < 4)
					{
						if (p_task_system_dta->color_leido == p_task_system_dta->lista_colores[p_task_system_dta->nivel_leido])
						{
							p_task_system_dta->nivel_leido++;
							p_task_system_dta->color_leido = 4;
							p_task_system_dta->tick = DEL_SYS_LEER_ESPERA;
						}
						else
						{
							/* GAME OVER */
							task_system_end_game(p_task_system_dta, ST_SYS_GAME_OVER);
							put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_GAME_OVER);
						}
					}

					/* Gana el nivel y mostrar proxima secuencia */
					if (p_task_system_dta->nivel_leido >= p_task_system_dta->nivel_actual && p_task_system_dta->state != ST_SYS_GAME_OVER)
					{
						p_task_system_dta->nivel_actual++;
						p_task_system_dta->mostrar_sec = true;
						p_task_system_dta->state = ST_SYS_MOSTRAR_SEC;
						p_task_system_dta->tick = DEL_SYS_PAUSA_NIVEL;
					}
				}
				else
				{
					/* Temporizador del nivel agotado: GAME OVER */
					task_system_end_game(p_task_system_dta, ST_SYS_GAME_OVER);
					put_event_task_buzzer(EV_BUZZER_ON, ID_TONE_GAME_OVER);
				}
			}
			break;

		case ST_SYS_WIN:
			{
				/* Se muestra el mensaje final y se ignoran los eventos */
				p_task_system_dta->flag = false;

				if (p_task_system_dta->tick > 0)
				{
					p_task_system_dta->tick--;
				}
				else
				{
					/* Vuelve al modo SET_UP (menú principal) */
					task_system_leds_off();
					task_system_flush_events(p_task_system_dta);

					task_system_dta_list[SET_UP].state = ST_SYS_DIFFICULT;
					task_system_dta_list[SET_UP].state_prev = ST_SYS_QTY;
					task_system_dta_list[SET_UP].flag = false;
					task_system_set_mode(SET_UP);
				}
			}
			break;

		case ST_SYS_GAME_OVER:
			{
				/* Se muestra el mensaje final y se ignoran los eventos */
				p_task_system_dta->flag = false;

				if (p_task_system_dta->tick > 0)
				{
					p_task_system_dta->tick--;
				}
				else
				{
					/* Vuelve al modo SET_UP (menú principal) */
					put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GAME_OVER);

					task_system_leds_off();
					task_system_flush_events(p_task_system_dta);

					task_system_dta_list[SET_UP].state = ST_SYS_DIFFICULT;
					task_system_dta_list[SET_UP].state_prev = ST_SYS_QTY;
					task_system_dta_list[SET_UP].flag = false;
					task_system_set_mode(SET_UP);
				}
			}
			break;

		default:

			task_system_leds_off();
			put_event_task_buzzer(EV_BUZZER_OFF, ID_TONE_GREEN);
			task_system_flush_events(p_task_system_dta);

			task_system_dta_list[SET_UP].state = ST_SYS_WELCOME;
			task_system_dta_list[SET_UP].state_prev = ST_SYS_QTY;
			task_system_dta_list[SET_UP].tick = 0;
			task_system_dta_list[SET_UP].flag = false;
			task_system_set_mode(SET_UP);

			break;
	}

	/* Actualiza el LCD solo si seguimos en NORMAL */
	if (NORMAL == g_task_system_mode)
	{
		task_system_refresh_display(p_task_system_dta);
	}
}

void task_system_set_mode(task_system_mode_t task_system_mode)
{
	g_task_system_mode = task_system_mode;
}

/********************** end of file ******************************************/
