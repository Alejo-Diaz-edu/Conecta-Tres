#ifndef KEYPAD_H
#define KEYPAD_H

#include "stm32f4xx_hal.h"  // Cambiá f1xx por tu familia si usás F4, F0, etc.

/*
 * Pines usados:
 *   Filas    (salidas): PA1, PA3, PA5, PA7
 *   Columnas (EXTI):    PA0, PA2, PA4, PA6
 */

/* Inicializa el teclado: filas como OUTPUT, columnas como EXTI PULLDOWN */
void Keypad_Init(void);

/*
 * Devuelve el último carácter detectado y limpia el registro interno.
 * Retorna 0 si no se presionó ninguna tecla desde la última llamada.
 *
 * Uso típico en main:
 *   char key = Keypad_GetKey();
 *   if (key != 0) { ... }
 */
char Keypad_GetKey(void);
void Keypad_ClearKey(void);

/*
 * Debe ser llamada DENTRO del HAL_GPIO_EXTI_Callback del main.c:
 *
 *   void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
 *       Keypad_EXTI_Handler(GPIO_Pin);
 *   }
 */
void Keypad_EXTI_Handler(uint16_t GPIO_Pin);

#endif /* KEYPAD_H */
