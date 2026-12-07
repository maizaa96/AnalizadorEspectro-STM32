/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Ordenes a task_matrix.
 */

#ifndef TASK_MATRIX_INTERFACE_H_
#define TASK_MATRIX_INTERFACE_H_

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
	MATRIX_OFF,        /* apaga todos los LEDs */
	MATRIX_ESPECTRO    /* muestra las 8 barras */
} task_matrix_cmd_t;

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Desde app_callbacks.c (HAL_TIM_PWM_PulseFinishedCallback de htim1). Solo levanta un flag. */
extern void isr_matrix_dma_done(void);

extern void put_actuator_matrix(task_matrix_cmd_t cmd);
extern void put_matrix_niveles(const uint8_t niveles[N_BANDAS]);   /* 0..8 por barra; copia los datos */

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_MATRIX_INTERFACE_H_ */

/********************** end of file ******************************************/
