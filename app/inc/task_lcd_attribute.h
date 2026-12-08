/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Ordenes a task_lcd.
 */

#ifndef TASK_LCD_INTERFACE_H_
#define TASK_LCD_INTERFACE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>

/********************** macros ************************************************/

/********************** typedef ***********************************************/
typedef enum
{
	LCD_MODO_NORMAL,    /* modo + frecuencia pico */
	LCD_MODO_SETUP,     /* menu: ganancia y perfil */
	LCD_MODO_FALLA,     /* aviso de saturacion */
	LCD_GUARDADO_OK     /* confirmacion de guardado en SET_UP */
} task_lcd_cmd_t;

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Desde app_callbacks.c (HAL_I2C_MasterTxCpltCallback de hi2c1). Solo levanta un flag. */
extern void isr_lcd_i2c_done(void);

extern void put_actuator_lcd(task_lcd_cmd_t cmd);
extern void put_lcd_f_pico(uint16_t f_pico_hz);
extern void put_lcd_parametros(uint16_t ganancia, uint8_t perfil);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_LCD_INTERFACE_H_ */

/********************** end of file ******************************************/
