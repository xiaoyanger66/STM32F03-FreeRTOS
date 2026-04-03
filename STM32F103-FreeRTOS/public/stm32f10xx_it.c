#include "stm32f10xx_it.h"
#include "FreeRTOS.h"
#include "task.h"

void xPortSysTickHandler( void );
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
  if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
  {
     xPortSysTickHandler();
  }

}

