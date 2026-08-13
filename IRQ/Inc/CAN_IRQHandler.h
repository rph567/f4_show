#ifndef __CAN_IRQHandler_H
#define __CAN_IRQHandler_H

#include"EXTI_IRQHandler.h"
#include"main.h"
#include"can.h"

extern uint8_t LED_Cmd;
extern uint8_t LED_State;
extern uint32_t LED_Time;
extern uint8_t LED_num;

void CAN_SendReply(uint32_t id, uint8_t dlc, uint8_t b1, uint8_t b2);
#endif // __CAN_IRQHandler_H