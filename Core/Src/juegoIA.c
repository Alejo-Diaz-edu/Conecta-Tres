#include "juego.h"
#include "juegoIA.h"

#include "keypad.h"
#include "pantalla.h"
#include "colores.h"
#include "stm32f4xx_hal.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"

/* ------------------------------------------------------------------ *
 *  Estas variables y arreglos ya estan definidos (con linkage        *
 *  externo) en juego.c. NO se vuelven a definir aca: solo se          *
 *  declaran como "extern" para poder usarlos. Definirlos de nuevo     *
 *  en este archivo es lo que generaba los errores de linker           *
 *  "multiple definition of ...".                                      *
 * ------------------------------------------------------------------ */
extern uint8_t jugadorActual;extern uint8_t FILA1[4];
extern volatile int prueba;
extern volatile int Columna;
extern volatile int Fila;
extern uint8_t MatrizLeds[8][4];
extern uint8_t MatrizJuego[8][4];
extern int i;

#define MAX_LED 32

/* Variable usada para generar el movimiento aleatorio del Jugador 2 */
static int Random = 0;

void JuegoIA_RunLoop(void) {

do {
	if (Ganador == 0) {
	if (jugadorActual == 1U) { //LOOP JUGADOR 1 (controlado por teclado)
		prueba = 1;
		uint32_t tiempoTurno = HAL_GetTick();
		Set_LED(FILA1[0], colorJugador1.R, colorJugador1.G, colorJugador1.B);
		WS2812_Send();
		Keypad_ClearKey();
		uint32_t now4 = HAL_GetTick();
		do {} while (HAL_GetTick() - now4 < 20);

		do {
			do {
				switch (Keypad_GetKey()){
					case 1:
							i = (i-1+4)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;

					case 3:
							i = (i+1)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;
					default:
					break;
				}
				prueba = 2;
				Set_LED(FILA1[i], colorJugador1.R, colorJugador1.G, colorJugador1.B);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();

				uint32_t now6 = HAL_GetTick();
				do {} while (HAL_GetTick() - now6 < 10);

				Set_LED(FILA1[i], 0, 0, 0);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();


				uint32_t now5 = HAL_GetTick();
				do {} while (HAL_GetTick() - now5 < 10);

			} while ( HAL_GetTick() - tiempoTurno < 2000 && Keypad_GetKey() != 2);


			do {
				switch (Keypad_GetKey()){
					case 1:
							i = (i-1+4)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;

					case 3:
							i = (i+1)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;
					default:
					break;
				}
				prueba = 3;
				Set_LED(FILA1[i], colorJugador1.R, colorJugador1.G, colorJugador1.B);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();

				uint32_t now = HAL_GetTick();
				do {} while (HAL_GetTick() - now < 400);

				Set_LED(FILA1[i], 0, 0, 0);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();

				uint32_t now1 = HAL_GetTick();
				do {} while (HAL_GetTick() - now1 < 400);

			} while ( HAL_GetTick() - tiempoTurno >= 2000 && HAL_GetTick() - tiempoTurno < 4000 && Keypad_GetKey() != 2);


			do {
				switch (Keypad_GetKey()){
					case 1:
							i = (i-1+4)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;

					case 3:
							i = (i+1)%4;
							Musica_SonidoMovimiento();
							Keypad_ClearKey();
							break;
					default:
					break;
				}
				prueba = 4;
				Set_LED(FILA1[i], colorJugador1.R, colorJugador1.G, colorJugador1.B);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();

				uint32_t now2 = HAL_GetTick();
				do {} while (HAL_GetTick() - now2 < 200);

				Set_LED(FILA1[i], 0, 0, 0);
				Set_LED(FILA1[(i+1)%4], 0, 0, 0);
				Set_LED(FILA1[(i+2)%4], 0, 0, 0);
				Set_LED(FILA1[(i+3)%4], 0, 0, 0);
				WS2812_Send();

				uint32_t now3 = HAL_GetTick();
				do {} while (HAL_GetTick() - now3 < 200);

			} while ( HAL_GetTick() - tiempoTurno >= 4000 && HAL_GetTick() - tiempoTurno < 8000 && Keypad_GetKey() != 2);

			if ( HAL_GetTick() - tiempoTurno >= 10000 && Keypad_GetKey() != 2) {
				prueba = 5;
				uint32_t now7 = HAL_GetTick();
				do {} while (HAL_GetTick() - now7 < 100);
				Columna = i;
				soltar_ficha();
				Juego_CambiarJugador();
				JuegoIA_RunLoop();
			}
			else if ( Keypad_GetKey() == 2) {
				soltar_ficha();
				Juego_CambiarJugador();
				JuegoIA_RunLoop();
			};

	}while (Keypad_GetKey() != 2);
}
	else { //LOOP JUGADOR 2 (movimiento aleatorio)
		prueba = 1;
				uint32_t tiempoTurno = HAL_GetTick();
				Set_LED(FILA1[0], colorJugador2.R, colorJugador2.G, colorJugador2.B);
				WS2812_Send();
				Keypad_ClearKey();
				uint32_t now4 = HAL_GetTick();
				do {} while (HAL_GetTick() - now4 < 20);
				do {
					do {
						Random = 1 + rand() % 3;

						switch (Random){
							case 1:
									i = (i-1+4)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;

							case 3:
									i = (i+1)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;
							default:
							break;
						}
						prueba = 2;
						Set_LED(FILA1[i], colorJugador2.R, colorJugador2.G, colorJugador2.B);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now6 = HAL_GetTick();
						do {} while (HAL_GetTick() - now6 < 10);

						Set_LED(FILA1[i], 0, 0, 0);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now5 = HAL_GetTick();
						do {} while (HAL_GetTick() - now5 < 10);

					} while ( HAL_GetTick() - tiempoTurno < 2000 && Keypad_GetKey() != 2);


					do {
						Random = 1 + rand() % 3;

						switch (Random){
							case 1:
									i = (i-1+4)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;

							case 3:
									i = (i+1)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;
							default:
							break;
						}
						prueba = 3;
						Set_LED(FILA1[i], colorJugador2.R, colorJugador2.G, colorJugador2.B);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now = HAL_GetTick();
						do {} while (HAL_GetTick() - now < 400);

						Set_LED(FILA1[i], 0, 0, 0);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now1 = HAL_GetTick();
						do {} while (HAL_GetTick() - now1 < 400);

					} while ( HAL_GetTick() - tiempoTurno >= 2000 && HAL_GetTick() - tiempoTurno < 4000 && Keypad_GetKey() != 2);


					do {
						Random = 1 + rand() % 3;

						switch (Random){
							case 1:
									i = (i-1+4)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;

							case 3:
									i = (i+1)%4;
									Musica_SonidoMovimiento();
									Keypad_ClearKey();
									break;
							default:
							break;
						}
						prueba = 4;
						Set_LED(FILA1[i], colorJugador2.R, colorJugador2.G, colorJugador2.B);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now2 = HAL_GetTick();
						do {} while (HAL_GetTick() - now2 < 200);

						Set_LED(FILA1[i], 0, 0, 0);
						Set_LED(FILA1[(i+1)%4], 0, 0, 0);
						Set_LED(FILA1[(i+2)%4], 0, 0, 0);
						Set_LED(FILA1[(i+3)%4], 0, 0, 0);
						WS2812_Send();

						uint32_t now3 = HAL_GetTick();
						do {} while (HAL_GetTick() - now3 < 200);

					} while ( HAL_GetTick() - tiempoTurno >= 2000 && HAL_GetTick() - tiempoTurno < 4000 && Keypad_GetKey() != 2);

					if ( HAL_GetTick() - tiempoTurno >= 4000 ) {
						prueba = 5;
						uint32_t now7 = HAL_GetTick();
						do {} while (HAL_GetTick() - now7 < 100);
						Columna = i;
						soltar_ficha();
						Juego_CambiarJugador();
						JuegoIA_RunLoop();
					}
					else if ( Keypad_GetKey() == 2) {
						soltar_ficha();
						Juego_CambiarJugador();
						JuegoIA_RunLoop();
					};

			}while (Keypad_GetKey() != 2 && Ganador == 0);
	}
	};
 } while (Ganador == 0);
}
