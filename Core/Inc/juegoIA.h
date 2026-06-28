/*
 * juegoIA.h
 *
 *  Created on: Jun 26, 2026
 *      Author: Alejo
 */

#ifndef INC_JUEGOIA_H_
#define INC_JUEGOIA_H_

#include <stdint.h>

/* Variables globales */

extern uint8_t Ganador;
extern volatile int Columna;
extern volatile int Fila;

extern uint8_t MatrizJuego[8][4];
extern uint8_t MatrizLeds[8][4];

/* Funciones */

void JuegoIA_RunLoop(void);
void Juego_CambiarJugador(void);
void soltar_ficha(void);

#endif /* INC_JUEGOIA_H_ */
