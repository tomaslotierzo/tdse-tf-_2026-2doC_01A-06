#include "main.h"
#include "task_buzzer_attribute.h"
#include "task_buzzer_interface.h"

/* --- CONFIGURACIÓN DE HARDWARE (Modificar según tu .ioc) --- */
extern TIM_HandleTypeDef htim2; // Reemplaza con tu timer (ej. htim3)
#define BUZZER_TIM &htim2
#define BUZZER_CH TIM_CHANNEL_1 // Reemplaza con tu canal
/* ----------------------------------------------------------- */

#define BUZZER_CFG_QTY (sizeof(task_buzzer_cfg_list)/sizeof(task_buzzer_cfg_t))

/* Configuración de tonos: Cambia el arr_value para afinar cada nota */
/* Mientras más chico el número, más aguda la nota */
const task_buzzer_cfg_t task_buzzer_cfg_list[] = {
    {ID_TONE_GREEN,  2000},
    {ID_TONE_RED,    1500},
    {ID_TONE_YELLOW, 1000},
    {ID_TONE_BLUE,   500},
	{ID_TONE_GAME_OVER,   100}
};

task_buzzer_dta_t task_buzzer_dta;

void task_buzzer_statechart(void);

void task_buzzer_init(void *parameters)
{
    task_buzzer_dta.state = ST_BUZZER_OFF;
    task_buzzer_dta.event = EV_BUZZER_OFF;
    task_buzzer_dta.flag = false;

    // Asegura que el PWM arranque apagado
    HAL_TIM_PWM_Stop(BUZZER_TIM, BUZZER_CH);
}

void task_buzzer_update(void *parameters)
{
    task_buzzer_statechart();
}

void put_event_task_buzzer(task_buzzer_ev_t event, task_buzzer_id_t tone_id)
{
    task_buzzer_dta.event = event;
    task_buzzer_dta.active_tone = tone_id;
    task_buzzer_dta.flag = true;
}

void task_buzzer_statechart(void)
{
    if (true == task_buzzer_dta.flag)
    {
        task_buzzer_dta.flag = false;

        switch (task_buzzer_dta.state)
        {
            case ST_BUZZER_OFF:
                if (EV_BUZZER_ON == task_buzzer_dta.event)
                {
                    // Buscar la configuración del tono
                    for (uint32_t i = 0; i < BUZZER_CFG_QTY; i++)
                    {
                        if (task_buzzer_cfg_list[i].identifier == task_buzzer_dta.active_tone)
                        {
                            uint32_t arr = task_buzzer_cfg_list[i].arr_value;

                            // Ajustar frecuencia (ARR) y Duty Cycle al 50% (ARR/2)
                            __HAL_TIM_SET_AUTORELOAD(BUZZER_TIM, arr);
                            __HAL_TIM_SET_COMPARE(BUZZER_TIM, BUZZER_CH, arr / 2);

                            HAL_TIM_PWM_Start(BUZZER_TIM, BUZZER_CH);
                            break;
                        }
                    }
                    task_buzzer_dta.state = ST_BUZZER_ON;
                }
                break;

            case ST_BUZZER_ON:
                if (EV_BUZZER_OFF == task_buzzer_dta.event)
                {
                    HAL_TIM_PWM_Stop(BUZZER_TIM, BUZZER_CH);
                    task_buzzer_dta.state = ST_BUZZER_OFF;
                }
                else if (EV_BUZZER_ON == task_buzzer_dta.event)
                {
                    // Por si cambia de nota sin apagarse previamente
                    for (uint32_t i = 0; i < BUZZER_CFG_QTY; i++)
                    {
                        if (task_buzzer_cfg_list[i].identifier == task_buzzer_dta.active_tone)
                        {
                            uint32_t arr = task_buzzer_cfg_list[i].arr_value;
                            __HAL_TIM_SET_AUTORELOAD(BUZZER_TIM, arr);
                            __HAL_TIM_SET_COMPARE(BUZZER_TIM, BUZZER_CH, arr / 2);
                            break;
                        }
                    }
                }
                break;

            default:
                HAL_TIM_PWM_Stop(BUZZER_TIM, BUZZER_CH);
                task_buzzer_dta.state = ST_BUZZER_OFF;
                break;
        }
    }
}
