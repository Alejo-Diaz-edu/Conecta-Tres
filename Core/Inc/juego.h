#ifndef JUEGO_H
#define JUEGO_H

#include <stdint.h>

void Juego_Init(void);
void Juego_RunLoop(void);
void Juego_CambiarJugador(void);
void Juego_ResetTurnTimer(void);
void Juego_UpdateTurnTimer(void);
uint8_t Juego_GetJugadorActual(void);
uint8_t Juego_GetTiempoRestante(void);
void soltar_ficha(void);
void detectar_Ganador(void);
extern uint8_t Ganador;
void Juego_Reset(void);
#endif /* JUEGO_H */
