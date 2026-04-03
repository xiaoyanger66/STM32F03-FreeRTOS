#include "led.h"

/*设置PB5-LED3,PE5-LED2引脚*/

// LED初始化
// LED引脚设置为通用推挽输出模式(CNF=00,MODE=11)
void LED_Init(void)
{
    // 配置时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;

    // 配置引脚工作模式
    GPIOB->CRL &= ~GPIO_CRL_CNF5;
    GPIOB->CRL |= GPIO_CRL_MODE5;

    GPIOE->CRL &= ~GPIO_CRL_CNF5;
    GPIOE->CRL |= GPIO_CRL_MODE5;

    // 设置引脚初始电平为高电平
    GPIOB->ODR |= GPIO_ODR_ODR5;
    GPIOE->ODR |= GPIO_ODR_ODR5;
}

//LED开
void LED_On(GPIO_TypeDef *LEDx_Port, uint16_t LEDx_PIN)
{
    LEDx_Port->ODR &= ~LEDx_PIN;
}

//LED关
void LED_Off(GPIO_TypeDef *LEDx_Port, uint16_t LEDx_PIN)
{
    LEDx_Port->ODR |= LEDx_PIN;
}

//LED翻转
void LED_Toggle(GPIO_TypeDef * LEDx_Port,uint16_t LEDx_PIN)
{
    LEDx_Port->ODR ^= LEDx_PIN;
}
