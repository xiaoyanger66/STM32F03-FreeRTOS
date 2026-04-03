#include "usertask.h"

#define start_task_size 128
#define start_task_prioty 1
TaskHandle_t start_task_handle = NULL;
void start_task(void *pvParameters);

#define led2_task_size 128
#define led2_task_prioty 1
TaskHandle_t led2_task_handle = NULL;
void led2_task(void *pvParameters);

#define led3_task_size 128
#define led3_task_prioty 1
TaskHandle_t led3_task_handle = NULL;
void led3_task(void *pvParameters);

void freertos_start_task()
{

    // 创建任务
    xTaskCreate(
        (TaskFunction_t)start_task,
        (const char *)start_task, /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
        start_task_size,
        NULL,
        (UBaseType_t)start_task_prioty,
        (TaskHandle_t *)&start_task_handle);

    // 启动任务调度
    vTaskStartScheduler();
}

void start_task(void *pvParameters)

{
    // 进入临界区
    taskENTER_CRITICAL();

    // 创建任务
    xTaskCreate(
        (TaskFunction_t)led2_task,
        (const char *)led2_task, /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
        led2_task_size,
        NULL,
        (UBaseType_t)led2_task_prioty,
        (TaskHandle_t *)&led2_task_handle);
    xTaskCreate(
        (TaskFunction_t)led3_task,
        (const char *)led3_task, /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
        led3_task_size,
        NULL,
        (UBaseType_t)led3_task_prioty,
        (TaskHandle_t *)&led2_task_handle);

    // 删除任务
    vTaskDelete(NULL);
    // 退出临界区
    taskEXIT_CRITICAL();
}
void led2_task(void *pvParameters)
{
    while (1)
    {
        /* code */
        printf("run_led2_task\n");
        LED_Toggle(LED2_Port,LED2_PIN);
        vTaskDelay(1000);
    }
    
}
void led3_task(void *pvParameters)
{
    while (1)
    {
        /* code */
        printf("run_led3_task\n");
        LED_Toggle(LED3_Port,LED3_PIN);
        vTaskDelay(1000);
    }
    
}

