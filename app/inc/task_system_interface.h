/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Cola de eventos y configuracion activa de task_system.
 */

#ifndef TASK_SYSTEM_INTERFACE_H_
#define TASK_SYSTEM_INTERFACE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include <stdbool.h>
#include "task_system.h"

/********************** macros ************************************************/
/* Eventos pendientes que guarda la cola (buffer circular). */
#define TASK_SYSTEM_QUEUE_LEN  8

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Cola de eventos. Solo se escribe desde las tareas, nunca desde una ISR. */
extern void init_event_task_system(void);
extern void put_event_task_system(task_system_ev_t event);
extern task_system_ev_t get_event_task_system(void);
extern bool any_event_task_system(void);

/* Modo actual de la FSM */
extern task_system_st_t get_system_mode(void);

/* Configuracion activa (la que se carga de flash y se aplica al salir de SET_UP) */
extern uint16_t get_sys_ganancia(void);
extern void set_sys_ganancia(uint16_t val);
extern uint8_t get_sys_brillo(void);
extern void set_sys_brillo(uint8_t val);
extern uint8_t get_sys_perfil(void);
extern void set_sys_perfil(uint8_t val);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_INTERFACE_H_ */

/********************** end of file ******************************************/
