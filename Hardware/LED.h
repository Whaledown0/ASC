#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

// 硬件配置（请根据实际电路修改）
#define LED_PORT GPIOB
#define LED_PINS (GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15)
#define LED_NUM 4

// 速度等级枚举
typedef enum {
    LED_SPEED_SLOW = 0,
    LED_SPEED_MEDIUM,
    LED_SPEED_FAST,
    LED_SPEED_MAX
} LED_SpeedLevel;

// 方向枚举
typedef enum {
    LED_DIR_FORWARD = 0,
    LED_DIR_BACKWARD
} LED_Direction;

// 函数声明（保持原有名称）
void LED_Init(void);
void Update_LED_Params(int32_t speed, int32_t dir);
void LED_Tick(void);

#endif 
