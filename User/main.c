#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Menu.h"
#include <string.h>
#include "LED.h"
#include "timer.h"  // 添加定时器头文件
#include "Encoder.h"

int main(void)
{
    Timer_Init();
	Encoder_Init();	
    
    Key_Init();
    OLED_Init();
    OLED_Clear();
    OLED_ShowString(1, 1, "Initializing...");
    Delay_ms(100);
    LED_Init();
    
    Update_LED_Params(0,0);
    LED_Tick();
    OLED_Clear();
    while (1)
    {
        Main_Menu();
        Delay_ms(10);  
    }
}
