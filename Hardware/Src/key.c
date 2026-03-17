#include "key.h"
#include "stm32_hal_legacy.h"
#include <stdint.h>

uint8_t key_get_state(void)
{
    static uint8_t state = 0;
    uint8_t read_key = HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin);
    static uint32_t key_press_time = 0;
    switch (state) 
    {
        case 0:
            if(read_key == 0)
            {
                state = 1;
                key_press_time = Timer_System_Count_;
            }
            break;
        case 1:
            if(Timer_System_Count_ - key_press_time >= 1)
            {
                if(read_key == 0)
                {
                    state = 2;
                    return 0;
                }
                else 
                {
                    state = 0;
                }
            }
            break;
        case 2:
            if(read_key == 1)
            {
                state = 3;
                key_press_time = Timer_System_Count_;
            }
            break;
        case 3:
            if(Timer_System_Count_ - key_press_time >= 1)
            {
                if(read_key == 1)
                {
                    state = 0;
                }
                else 
                {
                    state = 2;
                }
            }
            break;
        default:
            state = 0;
            break;
    }
    
    return 1;
}