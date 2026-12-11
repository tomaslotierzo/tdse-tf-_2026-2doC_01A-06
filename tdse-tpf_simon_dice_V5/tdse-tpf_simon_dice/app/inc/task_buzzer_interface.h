#ifndef TASK_BUZZER_INTERFACE_H_
#define TASK_BUZZER_INTERFACE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "task_buzzer_attribute.h"

void task_buzzer_init(void *parameters);
void task_buzzer_update(void *parameters);
void put_event_task_buzzer(task_buzzer_ev_t event, task_buzzer_id_t tone_id);

#ifdef __cplusplus
}
#endif

#endif /* TASK_BUZZER_INTERFACE_H_ */
