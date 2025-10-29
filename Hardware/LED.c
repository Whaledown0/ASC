#include "stm32f10x.h"  
#include "Delay.h"
#include "Key.h"
#include "timer.h"  // 添加定时器头文件

// 全局变量定义
uint8_t current_speed = 0;
uint8_t current_direction = 0;

// 静态变量定义
static uint32_t system_tick = 0;  // 这个变量现在在定时器中断中更新
static uint32_t last_update_time = 0;
static uint8_t current_led = 0;

// 声明外部函数（在timer.c中定义）
extern uint32_t Get_SystemTick(void);

void LED_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 初始全部熄灭
    GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);
}

void Update_LED_Params(int8_t speed, int8_t dir)
{
    current_speed = speed;
    current_direction = dir;
}

void LED_Tick(void)
{
    uint32_t current_time = Get_SystemTick();
    uint32_t delay_time;
    
    switch(current_speed) {
        case 0: delay_time = 50; break;
        case 1: delay_time = 100; break;
        case 2: delay_time = 20; break; 
    }
    
    // 非阻塞延时检查
    if(current_time - last_update_time >= delay_time) {
        last_update_time = current_time;
        
        // 先熄灭所有LED
        GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);
        
        // 点亮当前LED
        if(current_direction == 0) {
            // 正向
            switch(current_led) {
                case 0: GPIO_SetBits(GPIOB, GPIO_Pin_12); break;
                case 1: GPIO_SetBits(GPIOB, GPIO_Pin_13); break;
                case 2: GPIO_SetBits(GPIOB, GPIO_Pin_14); break;
                case 3: GPIO_SetBits(GPIOB, GPIO_Pin_15); break;
            }
        } else {
            // 反向
            switch(current_led) {
                case 0: GPIO_SetBits(GPIOB, GPIO_Pin_15); break;
                case 1: GPIO_SetBits(GPIOB, GPIO_Pin_14); break;
                case 2: GPIO_SetBits(GPIOB, GPIO_Pin_13); break;
                case 3: GPIO_SetBits(GPIOB, GPIO_Pin_12); break;
            }
        }
        
        current_led = (current_led + 1) % 4;
    }
}
