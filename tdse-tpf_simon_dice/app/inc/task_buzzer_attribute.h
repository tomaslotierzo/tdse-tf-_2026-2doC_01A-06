#ifndef TASK_BUZZER_ATTRIBUTE_H_
#define TASK_BUZZER_ATTRIBUTE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/* Events to excite Task Buzzer */
typedef enum task_buzzer_ev {
    EV_BUZZER_OFF,
    EV_BUZZER_ON
} task_buzzer_ev_t;

/* States of Task Buzzer */
typedef enum task_buzzer_st {
    ST_BUZZER_OFF,
    ST_BUZZER_ON
} task_buzzer_st_t;

/* Identifier for Buzzer Tones */
typedef enum task_buzzer_id {
    ID_TONE_GREEN,
    ID_TONE_RED,
    ID_TONE_YELLOW,
    ID_TONE_BLUE,
	ID_TONE_GAME_OVER
} task_buzzer_id_t;

/* Configuración de cada tono (Mapea el ID con el valor ARR del PWM) */
typedef struct
{
    task_buzzer_id_t    identifier;
    uint32_t            arr_value; // Modifica este valor para cambiar la frecuencia/tono
} task_buzzer_cfg_t;

/* Datos de estado del único buzzer */
typedef struct
{
    task_buzzer_st_t    state;
    task_buzzer_ev_t    event;
    task_buzzer_id_t    active_tone;
    bool                flag;
} task_buzzer_dta_t;

extern task_buzzer_dta_t task_buzzer_dta;

#ifdef __cplusplus
}
#endif

#endif /* TASK_BUZZER_ATTRIBUTE_H_ */
