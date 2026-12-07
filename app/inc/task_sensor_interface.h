/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Valores filtrados de las entradas, de solo lectura.
 */

#ifndef TASK_SENSOR_INTERFACE_H_
#define TASK_SENSOR_INTERFACE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ************************************************/
/* Bits de get_sensor_dip_switches(): 1 = switch en ON */
#define DIP_SW0_MASK     (1u << 0)    /* pide SET_UP */
#define DIP_SW1_MASK     (1u << 1)
#define DIP_SW2_MASK     (1u << 2)
#define DIP_SW3_MASK     (1u << 3)
#define DIP_PERFIL_MASK  (DIP_SW1_MASK | DIP_SW2_MASK | DIP_SW3_MASK)

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* task_sensor tambien postea EV_SYS_SETUP_ON/OFF y EV_SYS_BTN_OK a task_system. */
extern uint16_t get_sensor_pot(void);             /* 0..4095 */
extern uint8_t get_sensor_dip_switches(void);
extern bool get_sensor_btn_ok_pressed(void);      /* se borra al leer */

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SENSOR_INTERFACE_H_ */

/********************** end of file ******************************************/
