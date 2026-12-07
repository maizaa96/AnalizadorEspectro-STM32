/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Ordenes a task_bt.
 */

#ifndef TASK_BT_INTERFACE_H_
#define TASK_BT_INTERFACE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include "app_config.h"

/********************** macros ************************************************/

/********************** typedef ***********************************************/
typedef enum
{
	BT_TELEMETRIA_ON,
	BT_TELEMETRIA_OFF,    /* no figura en el statechart: evita mandar datos viejos en SET_UP */
	BT_ALERTA_FALLA       /* reporta la saturacion */
} task_bt_cmd_t;

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Desde app_callbacks.c (HAL_UART_TxCpltCallback de huart1). Solo levanta un flag. */
extern void isr_bt_uart_done(void);

extern void put_actuator_bt(task_bt_cmd_t cmd);
extern void put_bt_datos(uint16_t f_pico_hz, const uint8_t niveles[N_BANDAS]);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_BT_INTERFACE_H_ */

/********************** end of file ******************************************/
