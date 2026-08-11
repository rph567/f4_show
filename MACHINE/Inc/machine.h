#ifndef MACHINE_H
#define MACHINE_H

/*作业：用一个按键作为输入，设计一个状态机，开始状态四个灯全灭，长摁开启流水灯（LED1 2），短摁一下切换到呼吸灯（LED3 4），状态切换加入蜂鸣器*/

typedef enum
{
    STATE_IDLE,         // 初始状态，四个灯全灭
    STATE_WATER_LED,  // 流水灯状态，LED1和LED2交替闪烁
    STATE_BREATH_LED  // 呼吸灯状态，LED3和LED4渐亮渐暗
} SystemState;

typedef enum
{
    KEY_NONE,
    SHORT_PRESS, // 短按
    LONG_PRESS   // 长按
} KeyPresstype;

extern volatile SystemState system_state;
extern volatile KeyPresstype key_press_type;

void state_machine_run(void);
void beep_hint(void);
void flow_led_update(void);
void all_led_off(void);

#endif