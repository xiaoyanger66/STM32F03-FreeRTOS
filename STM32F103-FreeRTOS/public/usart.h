#ifndef __USART_H_
#define __USART_H_

#define ON 1
#define OFF 0

#include "stm32f10x.h"

//串口初始化
void USART1_Init(uint32_t BaudRate);

//串口发送数据
void USART1_SendDate(char ch);

//串口接收数据
uint8_t USART1_ReceiveDate(void );

//开启/关闭串口中断
void USART1_InterrputSet(int status);


#endif
