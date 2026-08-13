#ifndef __CAN_IRQHandler_H
#define __CAN_IRQHandler_H

#include"EXTI_IRQHandler.h"
#include"main.h"
#include"can.h"

extern uint8_t LED_Cmd;
extern uint8_t LED_State;
extern uint32_t LED_Time;
extern uint8_t LED_now;
void CAN_SendReply1(uint32_t id, uint8_t dlc, uint8_t b1, uint8_t b2);
void CAN_SendReply2(uint32_t id, uint8_t dlc, uint8_t *data);

#endif // __CAN_IRQHandler_H