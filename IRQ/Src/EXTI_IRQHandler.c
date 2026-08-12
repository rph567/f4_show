#include"EXTI_IRQHandler.h"
#include"machine.h"

volatile uint8_t Beep_Trigger = 0;

 uint32_t key_press_tick = 0; //按下时刻
  uint8_t key_press =0;     //是否正在按住

 void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)    //按键按下那一刻触发一次，之后不松手过程中不触发，只检测下降沿
{
    if(GPIO_Pin == INPUT_Pin)
    {
        //记录按下时刻
        key_press_tick = HAL_GetTick();
        key_press = 1;
        //设置标志，主循环检测

        Beep_Trigger = 1;
    }

}                               