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

#ifndef TASK_SYSTEM_ATTRIBUTE_H_
#define TASK_SYSTEM_ATTRIBUTE_H_

#define TAMANO_LISTA 30

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/

/********************** macros ***********************************************/

/********************** typedef **********************************************/
/* Events to excite Task System */
typedef enum task_system_ev {
	EV_SYS_GREEN,
	EV_SYS_GREEN_OFF,
	EV_SYS_RED,
	EV_SYS_RED_OFF,
	EV_SYS_YELLOW,
	EV_SYS_YELLOW_OFF,
	EV_SYS_BLUE,
	EV_SYS_BLUE_OFF,
	/* Joystick: eje X (flanco de entrada a la zona) */
	EV_SYS_JOY_LEFT,
	EV_SYS_JOY_RIGHT,
	/* Pulsador del joystick (SW) */
	EV_SYS_JOY_SW,
	EV_SYS_JOY_SW_OFF
} task_system_ev_t;

/* State of Task System */
typedef enum task_system_st {
	/* Menu */
	ST_SYS_WELCOME,
	ST_SYS_DIFFICULT,
	ST_SYS_EASY,
	ST_SYS_HARD,
	ST_SYS_RECORD,
	ST_SYS_ERASED,
	ST_SYS_HISTORY,
	ST_SYS_SAVED_1,
	ST_SYS_SAVED_2,
	ST_SYS_SAVED_3,
	/* Juego */
	ST_SYS_START,
	ST_SYS_MOSTRAR_SEC,
	ST_SYS_TEMP_COLOR,
	ST_SYS_LEER_SEC,
	ST_SYS_WIN,
	ST_SYS_GAME_OVER,
	ST_SYS_QTY
} task_system_st_t;

/* Dificultad de la partida */
typedef enum task_system_dif {
	DIF_EASY,
	DIF_HARD
} task_system_dif_t;

typedef struct
{
	uint16_t			nivel_actual;
	uint16_t			color_mostrado;
	uint8_t				id_color_mostrado;

	uint16_t			nivel_leido;
	uint16_t			color_leido;

	uint8_t             lista_colores[TAMANO_LISTA];

	uint32_t			tick;
	task_system_st_t	state;
	task_system_ev_t	event;
	bool				flag;

	bool				mostrar_sec;
	bool				leer_color;

	/* Dificultad, puntaje y pantalla */
	task_system_dif_t	dificultad;
	uint32_t			tiempo_color_on;	/* [mS] LED encendido al mostrar la secuencia */
	uint32_t			tiempo_color_off;	/* [mS] pausa entre colores */
	uint32_t			puntaje;			/* puntaje final (pantallas WIN / GAME OVER) */
	bool				nuevo_record;
	task_system_st_t	state_prev;			/* ultimo estado dibujado en el LCD */
	uint16_t			nivel_prev;			/* ultimo nivel dibujado en el LCD */
} task_system_dta_t;

/********************** external data declaration ****************************/
extern task_system_dta_t task_system_dta_list[];

/********************** external functions declaration ***********************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
