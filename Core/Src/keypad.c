#include "keypad.h"

/* ------------------------------------------------------------------ */
/*  Variables internas del módulo (privadas)                           */
/* ------------------------------------------------------------------ */
static GPIO_InitTypeDef  _gpioInit       = {0};
static volatile char     _keyPressed     = 0;   // último botón detectado
static uint32_t          _previousMillis = 0;

/* ------------------------------------------------------------------ */
/*  Inicialización                                                      */
/* ------------------------------------------------------------------ */
void Keypad_Init(void)
{
    __HAL_RCC_GPIOE_CLK_ENABLE();

    /* --- Filas como salidas push-pull, todas en HIGH --- */
    _gpioInit.Pin   = GPIO_PIN_7 | GPIO_PIN_9 | GPIO_PIN_11 | GPIO_PIN_13;
    _gpioInit.Mode  = GPIO_MODE_OUTPUT_PP;
    _gpioInit.Pull  = GPIO_NOPULL;
    _gpioInit.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOE, &_gpioInit);

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 | GPIO_PIN_9 |
                              GPIO_PIN_11 | GPIO_PIN_13, GPIO_PIN_SET);

    /* --- Columnas como EXTI flanco de subida con PULLDOWN --- */
    _gpioInit.Pin  = GPIO_PIN_8 | GPIO_PIN_10 | GPIO_PIN_12 | GPIO_PIN_14;
    _gpioInit.Mode = GPIO_MODE_IT_RISING;
    _gpioInit.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(GPIOE, &_gpioInit);




    /* Habilita las líneas EXTI en el NVIC */
    HAL_NVIC_SetPriority(EXTI0_IRQn,     0, 0);
    HAL_NVIC_EnableIRQ  (EXTI0_IRQn);

    HAL_NVIC_SetPriority(EXTI2_IRQn,     0, 0);
    HAL_NVIC_EnableIRQ  (EXTI2_IRQn);

    HAL_NVIC_SetPriority(EXTI4_IRQn,     0, 0);
    HAL_NVIC_EnableIRQ  (EXTI4_IRQn);

    HAL_NVIC_SetPriority(EXTI9_5_IRQn,   0, 0);
    HAL_NVIC_EnableIRQ  (EXTI9_5_IRQn);
}

/* ------------------------------------------------------------------ */
/*  Leer y limpiar la tecla detectada                                   */
/* ------------------------------------------------------------------ */
char Keypad_GetKey(void)
{
    return _keyPressed;
}

void Keypad_ClearKey(void)
{
    _keyPressed = 0;
}

/* ------------------------------------------------------------------ */
/*  Handler de interrupción — SOLO llamar desde HAL_GPIO_EXTI_Callback      */
/* ------------------------------------------------------------------ */
void Keypad_EXTI_Handler(uint16_t GPIO_Pin)
{
    uint32_t now = HAL_GetTick();
    if (now - _previousMillis < 10) return;   // debounce 10 ms
    _previousMillis = now;

    /* Solo nos interesan nuestras columnas */
    if (GPIO_Pin != GPIO_PIN_8 && GPIO_Pin != GPIO_PIN_10 &&
        GPIO_Pin != GPIO_PIN_12 && GPIO_Pin != GPIO_PIN_14) return;

    /* --- Reconfigura columnas como INPUT simple durante el escaneo --- */
    _gpioInit.Pin  = GPIO_PIN_8 | GPIO_PIN_10 | GPIO_PIN_12 | GPIO_PIN_14;
    _gpioInit.Mode = GPIO_MODE_INPUT;
    _gpioInit.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOE, &_gpioInit);



    /*
     *  Mapa del teclado:
     *
     *         PA0    PA2    PA4    PA6
     *  PA1  [  1  ][  2  ][  3  ][  4  ]
     *  PA3  [  5  ][  6  ][  7  ][  8  ]
     *  PA5  [  9  ][ 10  ][ 11  ][ 12  ]
     *  PA7  [ 13  ][ 14  ][ 15  ][ 16  ]
     */

    /* --- FILA 1: PA1=HIGH, resto=LOW --- */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9 | GPIO_PIN_11 | GPIO_PIN_13, GPIO_PIN_RESET);
    if      (GPIO_Pin == GPIO_PIN_8 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8)) _keyPressed = 1;
    else if (GPIO_Pin == GPIO_PIN_10 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10)) _keyPressed = 2;
    else if (GPIO_Pin == GPIO_PIN_12 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_12)) _keyPressed = 3;
    else if (GPIO_Pin == GPIO_PIN_14 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_14)) _keyPressed = 4;

    /* --- FILA 2: PA3=HIGH, resto=LOW --- */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_13, GPIO_PIN_RESET);
    if      (GPIO_Pin == GPIO_PIN_8 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8)) _keyPressed = 5;
    else if (GPIO_Pin == GPIO_PIN_10 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10)) _keyPressed = 6;
    else if (GPIO_Pin == GPIO_PIN_12 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_12)) _keyPressed = 7;
    else if (GPIO_Pin == GPIO_PIN_14 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_14)) _keyPressed = 8;

    /* --- FILA 3: PA5=HIGH, resto=LOW --- */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 | GPIO_PIN_9 | GPIO_PIN_13, GPIO_PIN_RESET);
    if      (GPIO_Pin == GPIO_PIN_8 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8)) _keyPressed = 9;
    else if (GPIO_Pin == GPIO_PIN_10 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10)) _keyPressed = 10;
    else if (GPIO_Pin == GPIO_PIN_12 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_12)) _keyPressed = 11;
    else if (GPIO_Pin == GPIO_PIN_14 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_14)) _keyPressed = 12;

    /* --- FILA 4: PA7=HIGH, resto=LOW --- */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_13, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 | GPIO_PIN_9 | GPIO_PIN_11, GPIO_PIN_RESET);
    if      (GPIO_Pin == GPIO_PIN_8 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_8)) _keyPressed = 13;
    else if (GPIO_Pin == GPIO_PIN_10 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_10)) _keyPressed = 14;
    else if (GPIO_Pin == GPIO_PIN_12 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_12)) _keyPressed = 15;
    else if (GPIO_Pin == GPIO_PIN_14 && HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_14)) _keyPressed = 16;

    /* --- Restaura filas todas en HIGH --- */
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7 | GPIO_PIN_9 |
                              GPIO_PIN_11 | GPIO_PIN_13, GPIO_PIN_SET);

    /* --- Restaura columnas como EXTI --- */
    _gpioInit.Mode = GPIO_MODE_IT_RISING;
    _gpioInit.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(GPIOE, &_gpioInit);



}
