/*
    串口可以使用同步（有时钟）或者异步（无时钟）通信，大多数使用异步。

    串口通信用到寄存器：
     1.控制寄存器 CRx。波特率寄存器BRR 数据寄存器DR，状态寄存器SR。

     配置步骤：
      1.配置串口和引脚端口时钟 RCC。

      2.配置引脚工作模式--GPIOx的CRL或者CRH。

      3.配置串口波特率 BRR （可以赋值十进制或者十六进制 被赋值=时钟/想要的波特率）。

      4.配置数据位数、检验位、停止位（默认位8、无、1）使用默认的可以不用配置

      如果不使用中断下一步从第7步开始
      5.配置中断使能发送中断（CR1_TXEIE）、接收中断(CR1_RXENIE)、总线空闲监测（CR1_IDLEIE）
      6.配置中断嵌套向量NVIC：
                     //设置中断向量分组
                      NVIC_SetPriorityGrouping(3);
                     //设置usart1中断优先级
                     NVIC_SetPriority(USART1_IRQn,2);

                     //允许中断
                     NVIC_EnableIRQ(USART1_IRQn);

      7.开启发送（USART_CR1_TE）,接收（USART_CR1_RE）。

      8.开启串口 USART_CR1_UE

    发送接收数据通过向DR寄存器写和读数据实现

    串口中断服务函数 void USARTx_IRQHandler(void)
*/
#include "usart.h"
#include "led.h"
#include "stdio.h"
    extern uint16_t str[100];
extern uint16_t strcount;
extern uint8_t strflag;
// 串口初始化
void USART1_Init(uint32_t BaudRate)
{
    // 配置时钟（USART1，TX、RX的端口时钟）
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // 配置TX(PA9),RX(PA10)引脚的工作模式
    // TX(PA9)复用推挽输出模式（CNF=10,MODE=11）
    GPIOA->CRH &= ~GPIO_CRH_CNF9;
    GPIOA->CRH |= GPIO_CRH_CNF9_1;
    GPIOA->CRH |= GPIO_CRH_MODE9;
    // RX(PA10)浮空输入（CNF=01，MODE=00）
    GPIOA->CRH &= ~GPIO_CRH_CNF10;
    GPIOA->CRH |= GPIO_CRH_CNF10_0;
    GPIOA->CRH &= ~GPIO_CRH_MODE10;

    // 配置USART1
    // 配置波特率
    USART1->BRR = 72000000 / BaudRate;

    // 开启串口发送接收
    USART1->CR1 |= USART_CR1_TE;
    USART1->CR1 |= USART_CR1_RE;

    // 使能串口
    USART1->CR1 |= USART_CR1_UE;
}

// 串口发送数据
void USART1_SendDate(char ch)
{
    // 等待上一个数据发送完成
    while ((USART1->SR & USART_SR_TXE) == 0)
    {
        /* code */
    }
    // 将发送数据赋值给DR寄存器
    USART1->DR = ch;
}

// 串口接收数据
uint8_t USART1_ReceiveDate(void)
{
    // 等待上一个数据接收完
    while ((USART1->SR & USART_SR_RXNE) == 0)
    {
    }
    // 返回寄存器DR的值
    return USART1->DR;
}

// 开启/关闭串口中断
void USART1_InterrputSet(int status)
{

    if (status)
    {
        // 先关闭USART1
        USART1->CR1 &= ~USART_CR1_UE;
        // 开启接收中断
        USART1->CR1 |= USART_CR1_RXNEIE;
        // 开启总线监测中断
        USART1->CR1 |= USART_CR1_IDLEIE;

        // 配置中断嵌套向量NVIC
        // 设置中断向量分组
        NVIC_SetPriorityGrouping(3);
        // 设置usart1中断优先级
        NVIC_SetPriority(USART1_IRQn, 2);

        // 允许中断
        NVIC_EnableIRQ(USART1_IRQn);

        // 开启USART1
        USART1->CR1 |= USART_CR1_UE;
    }
}

// 串口中断服务函数

// void USART1_IRQHandler(void)
void USART1_IRQHandler(void)
{
    LED_Toggle(LED2_Port, LED2_PIN);
    // 如果接收到数据
    if (USART1->SR & USART_SR_RXNE)
    {
        str[strcount] = USART1->DR;
        strcount++;
    }
    // 如果检测到总线为空（数据接收完成）
    else if (USART1->SR & USART_SR_IDLE)
    {
        // 清除中断标志位
        USART1->SR;
        USART1->DR;
        strflag = 1;
    }
}
int fputc(int c, FILE *file)
{
    USART1_SendDate(c);
    return c;
}
