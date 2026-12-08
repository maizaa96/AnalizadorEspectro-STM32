#include <stdbool.h>
#include "task_lcd.h"
#include "task_lcd_attribute.h"

static volatile bool s_i2c_libre = true;
static task_lcd_cmd_t s_cmd = LCD_MODO_NORMAL;
static uint16_t s_f_pico_hz = 0;
static uint16_t s_ganancia = 0;
static uint8_t  s_perfil = 0;
static bool s_pendiente = false;

void task_lcd_init(void *parameters)
{
    (void)parameters;
    s_i2c_libre = true;
    s_pendiente = false;
    /* TODO: inicializar HD44780 por I2C1 */
}

void task_lcd_update(void *parameters)
{
    (void)parameters;

    if (s_pendiente && s_i2c_libre)
    {
        s_pendiente = false;
        (void)s_cmd;
        (void)s_f_pico_hz;
        (void)s_ganancia;
        (void)s_perfil;
        /* TODO: armar buffer y enviar por I2C1 + DMA */
    }
}

void isr_lcd_i2c_done(void)
{
    s_i2c_libre = true;
}

void put_actuator_lcd(task_lcd_cmd_t cmd)
{
    s_cmd = cmd;
    s_pendiente = true;
}

void put_lcd_f_pico(uint16_t f_pico_hz)
{
    s_f_pico_hz = f_pico_hz;
    s_pendiente = true;
}

void put_lcd_parametros(uint16_t ganancia, uint8_t perfil)
{
    s_ganancia = ganancia;
    s_perfil = perfil;
    s_pendiente = true;
}
