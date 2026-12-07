/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Matriz WS2812B de 8x8: arma el buffer PWM y lo envia por TIM1_CH1 + DMA.
 */

#ifndef TASK_MATRIX_H_
#define TASK_MATRIX_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/

/********************** macros ************************************************/

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
extern void task_matrix_init(void *parameters);
extern void task_matrix_update(void *parameters);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_MATRIX_H_ */

/********************** end of file ******************************************/
