#include "storage.h"

#define FLASH_CONFIG_ADDR   0x0801FC00UL
#define FLASH_MAGIC_NUMBER  0xA55A1234UL

typedef struct {
    uint32_t magic;
    uint8_t  ganancia;
    uint8_t  perfil;
    uint8_t  brillo;
} sys_flash_cfg_t;

void cargar_flash(uint8_t *ganancia, uint8_t *perfil, uint8_t *brillo)
{
    const sys_flash_cfg_t *p_flash = (const sys_flash_cfg_t *)FLASH_CONFIG_ADDR;

    if (FLASH_MAGIC_NUMBER == p_flash->magic)
    {
        *ganancia = p_flash->ganancia;
        *perfil   = p_flash->perfil;
        *brillo   = p_flash->brillo;
    }
    else
    {
        /* Valores por defecto si la Flash nunca fue escrita */
        *ganancia = 50;
        *perfil   = 0;
        *brillo   = 80;
    }
}

bool storage_save(const storage_cfg_t *cfg)
{
    (void)cfg;
    /* TODO: borrar página y escribir cfg en FLASH_CONFIG_ADDR */
    return true;
}
