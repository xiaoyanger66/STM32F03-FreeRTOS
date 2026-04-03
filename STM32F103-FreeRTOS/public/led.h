#ifndef __LED_H_
#define __LED_H_
#include "stm32f10x.h"

#define LED3_Port GPIOB
#define LED3_PIN GPIO_ODR_ODR5
#define LED2_Port GPIOE
#define LED2_PIN GPIO_ODR_ODR5


//LED初始化
void LED_Init(void);

//LED开
void LED_On(GPIO_TypeDef *LEDx_Port, uint16_t LEDx_PIN);

//LED关
void LED_Off(GPIO_TypeDef *LEDx_Port, uint16_t LEDx_PIN);

//LED翻转
void LED_Toggle(GPIO_TypeDef * LEDx_Port,uint16_t LEDx_PIN);


#endif
