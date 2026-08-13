#include "UART_IRQHandler.h"
#include "EXTI_IRQHandler.h"
uint8_t rx_buffer[100] = {0};

void Uart_Start_Recieve(void)
{
    //HAL_UART_Receive_IT(&huart1, rx_buffer, 5);
    HAL_UARTEx_ReceiveToIdle_IT(&huart1,rx_buffer,sizeof(rx_buffer));
}

// void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
// {
//     if (huart->Instance == USART1)
//     {

//         if (rx_buffer[0] == 0xFF)
//         {
//             for (uint8_t i = 1; i < 5; i++)
//             {
//                 if (rx_buffer[i] == 1)
//                 {
//                     Beep_Trigger++;
//                 }
//             }
//         }
//         HAL_UART_Receive_IT(&huart1, rx_buffer, 5);
//     }
// }

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1)
    {
        if (rx_buffer[0] == 0xFF)
        {
            for (uint8_t i = 1; i < Size; i++)
            {
                if (rx_buffer[i] == 1)
                {
                    Beep_Trigger++;
                }
            }
            HAL_UART_Transmit(&huart1, rx_buffer, Size, 100);
        }

       HAL_UARTEx_ReceiveToIdle_IT(&huart1, rx_buffer, sizeof(rx_buffer));
    }
}