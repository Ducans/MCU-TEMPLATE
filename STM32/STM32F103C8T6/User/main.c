#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

// 简单的延时函数
void Delay(uint32_t nCount)
{
    for(; nCount != 0; nCount--);
}

// LED初始化函数
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 开启GPIOC时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    
    // 配置PC13为推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 输出速度50MHz
    
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    // 初始状态：LED熄灭（PC13输出高电平）
    GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

int main(void)
{
    // 初始化LED
    LED_Init();
    
    while(1)
    {
        // LED熄灭（PC13输出高电平）
        GPIO_SetBits(GPIOC, GPIO_Pin_13);
        Delay(5000000);  // 延时
        
        // LED点亮（PC13输出低电平）
        GPIO_ResetBits(GPIOC, GPIO_Pin_13);
        Delay(5000000);  // 延时
    }
}
