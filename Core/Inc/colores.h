#ifndef COLORES_H
#define COLORES_H

#include <stdint.h>

typedef struct {
    uint8_t R;
    uint8_t G;
    uint8_t B;
} Color_t;

/* Declaraciones — la definición real está en colores.c */
extern Color_t colorJugador1;
extern Color_t colorJugador2;

void Colores_SiguienteJugador1(void);
void Colores_SiguienteJugador2(void);
#endif


 /*   switch (Keypad_GetKey()){
    					case 11:
    							G = G + 1;
    							Colores_SiguienteJugador1();
    							Musica_SonidoMovimiento();
    							Keypad_ClearKey();
    							break;

    					case 12:
    							H = H + 1;
    							Colores_SiguienteJugador2();
    							Musica_SonidoMovimiento();
    							Keypad_ClearKey();
    							break;
    					default:
    					break;
    				}*/
