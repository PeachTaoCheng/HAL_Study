#ifndef __FLASH_H__
#define __FLASH_H__

#include "stm32f1xx_hal.h"
#include "spi.h"

void Write_enable(void);
void Sector_Erase(uint32_t Address);
void send_data(uint32_t Address , uint8_t *Data, uint16_t Length);
void Read_data(uint32_t Address , uint8_t *Data, uint16_t Length);

#endif
