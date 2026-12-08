#include <stdbool.h>
#include <string.h>
#include "task_matrix.h"
#include "task_matrix_attribute.h"

static volatile bool s_dma_libre = true;
static task_matrix_cmd_t s_cmd = MATRIX_OFF;
static uint8_t s_niveles[N_BANDAS];
static bool s_pendiente = false;

void task_matrix_init(void *parameters)
{
    (void)parameters;
    s_dma_libre = true;
    s_pendiente = false;
    memset(s_niveles, 0, sizeof(s_niveles));
    /* TODO: apagar matriz WS2812B al arranque */
}

void task_matrix_update(void *parameters)
{
    (void)parameters;

    if (s_pendiente && s_dma_libre)
    {
        s_pendiente = false;
        (void)s_cmd;
        (void)s_niveles;
        /* TODO: armar buffer PWM y lanzar TIM1_CH1 + DMA */
    }
}

void isr_matrix_dma_done(void)
{
    s_dma_libre = true;
}

void put_actuator_matrix(task_matrix_cmd_t cmd)
{
    s_cmd = cmd;
    s_pendiente = true;
}

void put_matrix_niveles(const uint8_t niveles[N_BANDAS])
{
    if (niveles != NULL)
    {
        memcpy(s_niveles, niveles, sizeof(s_niveles));
    }
    s_pendiente = true;
}
