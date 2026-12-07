/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * FSM principal: modos NORMAL, SET_UP y FALLA (statechart del README).
 */

#ifndef TASK_SYSTEM_H_
#define TASK_SYSTEM_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ************************************************/

/********************** typedef ***********************************************/
typedef enum
{
	MODO_NORMAL,
	MODO_SET_UP,
	MODO_FALLA
} task_system_st_t;

typedef enum
{
	EV_SYS_IDLE = 0,
	EV_SYS_SETUP_ON,     /* task_sensor: DIP_SW0 paso a ON */
	EV_SYS_SETUP_OFF,    /* task_sensor: DIP_SW0 paso a OFF */
	EV_SYS_BTN_OK,       /* task_sensor: BTN_OK (solo se usa en SET_UP) */
	EV_DSP_BUF_READY,    /* task_dsp: tomo un bloque de 256 muestras */
	EV_DSP_DONE,         /* task_dsp: espectro nuevo disponible */
	EV_FLASH_OK,         /* guardado en flash terminado */
	EV_FLASH_ERROR       /* fallo al guardar (no figura en el statechart) */
} task_system_ev_t;

typedef struct
{
	task_system_st_t state;
	task_system_ev_t event;
	bool flag;
} task_system_dta_t;

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* NORMAL <-> FALLA no usa eventos: se resuelve con get_dsp_clipping() (flag_clipping).
 * Al iniciar, arranca en SET_UP si DIP_SW0 esta en ON (check_init del statechart). */
extern void task_system_init(void *parameters);
extern void task_system_update(void *parameters);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_H_ */

/********************** end of file ******************************************/
