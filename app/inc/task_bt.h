/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Telemetria ASCII por USART1 + DMA hacia el HM-10.
 */

#ifndef TASK_BT_H_
#define TASK_BT_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/

/********************** macros ************************************************/
#define TASK_BT_PERIODO_MS  200

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
extern void task_bt_init(void *parameters);
extern void task_bt_update(void *parameters);   /* cada TASK_BT_PERIODO_MS */

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_BT_H_ */

/********************** end of file ******************************************/
