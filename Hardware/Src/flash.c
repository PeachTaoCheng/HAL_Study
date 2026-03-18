#include "flash.h"
#include <stdint.h>
#include <sys/types.h>

void Write_enable(void)
{
    uint8_t Write_Data[1] = {0x06};
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, Write_Data, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void Wait_Busy(void)
{
    uint8_t cmd = 0x05; // 读状态寄存器-1 指令
    uint8_t status = 0x01;
    
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    while ((status & 0x01) == 0x01) // 检查状态寄存器的最低位 (BUSY位)
    {
        HAL_SPI_Receive(&hspi1, &status, 1, HAL_MAX_DELAY);
    }
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void Sector_Erase(uint32_t Address)
{
    uint8_t Write_Data[4] = {0x20, (uint8_t)(Address >> 16), (uint8_t)(Address >> 8), (uint8_t)Address};
    Write_enable();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, Write_Data, 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
    Wait_Busy(); // 等待擦除物理操作完成
}

void send_data(uint32_t Address , uint8_t *Data, uint16_t Length)
{
    Write_enable();
    Sector_Erase(Address);

    uint8_t Write_Data[Length + 4];
    Write_Data[0] = 0x02;
    Write_Data[1] = (uint8_t)(Address >> 16);
    Write_Data[2] = (uint8_t)(Address >> 8);
    Write_Data[3] = (uint8_t)Address;
    for (uint16_t i = 0; i < Length; i++)
    {
        Write_Data[i + 4] = Data[i];
    }
    Write_enable();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, Write_Data, Length + 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
    Wait_Busy(); // 等待写入物理操作完成
}

void Read_data(uint32_t Address , uint8_t *Data, uint16_t Length)
{
    uint8_t Write_Data[4] = {0x03, (uint8_t)(Address >> 16), (uint8_t)(Address >> 8), (uint8_t)Address};
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, Write_Data, 4, HAL_MAX_DELAY);
    HAL_SPI_Receive(&hspi1, Data, Length, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}
