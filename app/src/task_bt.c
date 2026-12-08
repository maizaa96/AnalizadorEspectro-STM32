#include <stdbool.h>
#include <string.h>
#include "task_bt.h"
#include "task_bt_attribute.h"

static volatile bool s_uart_libre = true;
static task_bt_cmd_t s_cmd = BT_TELEMETRIA_OFF;
static uint16_t s_f_pico_hz = 0;
static uint8_t  s_niveles[N_BANDAS];
static bool s_pendiente = false;

void task_bt_init(void *parameters)
{
    (void)parameters;
    s_uart_libre = true;
    s_pendiente = false;
    memset(s_niveles, 0, sizeof(s_niveles));
}

void task_bt_update(void *parameters)
{
    (void)parameters;

    if (s_pendiente && s_uart_libre)
    {
        s_pendiente = false;
        (void)s_cmd;
        (void)s_f_pico_hz;
        (void)s_niveles;
        /* TODO: formatear trama ASCII y enviar por USART1 + DMA */
    }
}

void isr_bt_uart_done(void)
{
    s_uart_libre = true;
}

void put_actuator_bt(task_bt_cmd_t cmd)
{
    s_cmd = cmd;
    s_pendiente = true;
}

void put_bt_datos(uint16_t f_pico_hz, const uint8_t niveles[N_BANDAS])
{
    s_f_pico_hz = f_pico_hz;
    if (niveles != NULL)
    {
        memcpy(s_niveles, niveles, sizeof(s_niveles));
    }
    s_pendiente = true;
}
