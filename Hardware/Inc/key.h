#ifndef __KEY_H__
#define __KEY_H__

#include "main.h"

#define KEY_GPIO_Port    GPIOB
#define KEY_Pin          GPIO_PIN_10

extern volatile uint32_t Timer_System_Count_;

uint8_t key_get_state(void);


#endif /* __KEY_H__ */