#include"machine.h"
#include"led.h"
#include"beep.h"
#include"tim.h"

volatile SystemState system_state = STATE_IDLE;
volatile KeyPresstype key_press_type = KEY_NONE;


static uint8_t flow_step = 0;
static uint32_t flow_last_tick = 0;

void all_led_off(void)
{
    LED_OFF(1);
    LED_OFF(2);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);  // LED3 灭
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);  // LED4 灭
}

void flow_led_update(void)
{
    uint32_t now = HAL_GetTick();
    if (now - flow_last_tick < 250){ // 每250ms更新

    return;}
    flow_last_tick = now;

    LED_OFF(1);
    LED_OFF(2);

    switch(flow_step){
        case 0: LED_ON(1); break;
        case 1: LED_ON(2); break;
    }

    flow_step = (flow_step + 1) % 2;

}

void state_machine_run(void)
{
    if(key_press_type != KEY_NONE)
    {
        Beep_Alarm(1);
        if(key_press_type == LONG_PRESS)
    
        {
            all_led_off();
            system_state = STATE_WATER_LED;
            flow_step = 0;
            flow_last_tick = HAL_GetTick();
        }
        else if(key_press_type == SHORT_PRESS)
        {
            all_led_off();
            if(system_state == STATE_IDLE){
                system_state = STATE_WATER_LED;
                flow_step = 0;
                flow_last_tick = HAL_GetTick();
            }
            else if(system_state == STATE_WATER_LED){
                system_state = STATE_BREATH_LED;
            }
            else if(system_state == STATE_BREATH_LED){
                system_state = STATE_WATER_LED;
            }
        }
        key_press_type = KEY_NONE;
    }

    switch(system_state)
    {
        case STATE_IDLE:
            all_led_off();
            break;
        case STATE_WATER_LED:
            flow_led_update();
            break;
        case STATE_BREATH_LED:

            // 呼吸灯逻辑
            break;
        default:
            break;
    }
}