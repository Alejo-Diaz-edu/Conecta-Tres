#include "stm32f4xx_hal.h"

#define MAX_LED 32

extern TIM_HandleTypeDef htim1;

uint8_t LED_Data[MAX_LED][4];
uint8_t LED_Mod[MAX_LED][4];

uint16_t pwmData[(24 * MAX_LED) + 50];

static volatile uint8_t ws2812_busy        = 0;
static volatile uint8_t ws2812_xfer_done   = 0;  // <-- nueva bandera

void Set_LED(int LEDnum, int Red, int Green, int Blue)
{
    LED_Data[LEDnum][0] = LEDnum;
    LED_Data[LEDnum][1] = Green;
    LED_Data[LEDnum][2] = Red;
    LED_Data[LEDnum][3] = Blue;
}

void WS2812_Send(void)
{
    uint32_t indx = 0;
    uint32_t color;

    /* Espera a que el DMA anterior termine */
    while (ws2812_busy);

    /* Detiene el DMA desde contexto de main, NO desde la ISR */
    if (ws2812_xfer_done)
    {
        HAL_TIM_PWM_Stop_DMA(&htim1, TIM_CHANNEL_1);
        ws2812_xfer_done = 0;
    }

    for (int i = 0; i < MAX_LED; i++)
    {
        color = ((LED_Data[i][1] << 16) | (LED_Data[i][2] << 8) | (LED_Data[i][3]));
        for (int j = 23; j >= 0; j--)
        {
            pwmData[indx++] = (color & (1 << j)) ? 60 : 30;
        }
    }
    for (int i = 0; i < 50; i++)
    {
        pwmData[indx++] = 0;
    }

    ws2812_busy = 1;
    HAL_TIM_PWM_Start_DMA(&htim1, TIM_CHANNEL_1, (uint32_t *)pwmData, indx);
}

/* El callback SOLO marca que terminó — nunca llama Stop_DMA */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        ws2812_xfer_done = 1;   // avisa para que main llame Stop_DMA
        ws2812_busy      = 0;   // desbloquea el while()
    }
}
void WS2812_WaitIdle(void)
{
    while (ws2812_busy);

    if (ws2812_xfer_done)
    {
        HAL_TIM_PWM_Stop_DMA(&htim1, TIM_CHANNEL_1);
        ws2812_xfer_done = 0;
    }
}
void HAL_TIM_PWM_PulseFinishedHalfCpltCallback(TIM_HandleTypeDef *htim)
{
    UNUSED(htim);
}
