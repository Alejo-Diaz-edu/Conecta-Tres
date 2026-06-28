#ifndef PANTALLA_H
#define PANTALLA_H

#include <stdint.h>

void Set_LED(int LEDnum, int Red, int Green, int Blue);
void WS2812_Send(void);
void WS2812_WaitIdle(void);

#endif
