/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Ordenes a task_actuator.
 */

#ifndef TASK_ACTUATOR_INTERFACE_H_
#define TASK_ACTUATOR_INTERFACE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ************************************************/
#define ID_LED_RUN   0

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
extern void put_actuator_status_led(uint8_t led_id, bool state);
extern void put_actuator_buzzer(bool state);

extern bool get_actuator_status_led_state(uint8_t led_id);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_ACTUATOR_INTERFACE_H_ */

/********************** end of file ******************************************/
