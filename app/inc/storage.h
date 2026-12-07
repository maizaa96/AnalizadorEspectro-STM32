/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Persistencia de la configuracion en la ultima pagina de la flash interna.
 */

#ifndef STORAGE_H_
#define STORAGE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdbool.h>
#include "app_types.h"

/********************** macros ************************************************/

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Carga la configuracion guardada. Devuelve false si la flash esta virgen o el
 * CRC no coincide; en ese caso cfg queda con los valores por defecto. */
extern bool storage_load(config_t *cfg);

/* Borra la pagina y escribe cfg. BLOQUEA ~20-40 ms (la CPU se detiene mientras
 * se borra la flash): llamar solo en GUARDAR_FLASH, con TIM3 pausado. */
extern bool storage_save(const config_t *cfg);

/* Valores por defecto (ganancia media, brillo medio, perfil 0). */
extern void storage_default(config_t *cfg);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* STORAGE_H_ */

/********************** end of file ******************************************/
