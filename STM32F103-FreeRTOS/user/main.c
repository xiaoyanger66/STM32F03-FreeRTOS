#include "stm32f10x.h"
#include "main.h"
#include "led.h"
#include "usart.h"
#include "string.h"  
#include "stdio.h"
#include "FreeRTOS.h"
#include "task.h"   
#include "usertask.h"

uint16_t str[100];
uint16_t strcount = 0;
uint8_t strflag = 0;

int main()
{
  LED_Init();
  USART1_Init(115200);
  USART1_InterrputSet(OFF);
  freertos_start_task();
  while (1)
  {

    if (strflag)
    {
      for (uint16_t i = 0; i <= strcount; i++)
      {
        USART1_SendDate(str[i]);
      }
      // 清空数组，将所有元素设为0
      memset(str, 0, sizeof(str));
      // 同时建议重置计数变量
      strcount = 0;
      strflag = 0;
    }
    LED_Toggle(LED3_Port, LED3_PIN);
		float a = 10.0;
	printf("a = %f\t",a);
		//USART1_SendDate('a');
		//printf("pwa = %d\t",pwma);

    //轮询方式收发数据
    // if(USART1->SR&USART_SR_RXNE)
    // {
    //   USART1_SendDate(USART1_ReceiveDate());
    // }
  }
}
