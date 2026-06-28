#include "juego.h"
#include "keypad.h"
#include "pantalla.h"
#include "colores.h"
#include "stm32f4xx_hal.h"

/* Se quita 'static': juegoIA.c necesita ver y compartir esta misma
 * variable (con linkage externo) para saber de quien es el turno. */
uint8_t jugadorActual = 1U;
uint8_t Ganador = 0;
uint8_t FILA1[] = { 31, 27, 23, 19 };
extern uint8_t LED_Data[32][4];

volatile int prueba = 0;
volatile int Columna = 0;
volatile int Fila = 0;

#define MAX_LED 32

uint8_t MatrizLeds[8][4] = {
		{31, 27, 23, 19},
		{30, 26, 22, 18},
		{29, 25, 21, 17},
		{28, 24, 20, 16},
		{15, 11, 7, 3},
		{14, 10, 6, 2},
		{13, 9, 5, 1},
		{12, 8, 4, 0},
};
uint8_t MatrizJuego[8][4] = {
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
		{0, 0, 0, 0},
};



void Juego_CambiarJugador(void) {
	jugadorActual = (jugadorActual == 1U) ? 2U : 1U;
}

void Juego_Reset(void)
{
	for (int f = 0; f < 8; f++)
	{
		for (int c = 0; c < 4; c++)
		{
			MatrizJuego[f][c] = 0;
		}
	}
	jugadorActual = 1U;
	Ganador = 0;
}


int i = 0;
void Juego_RunLoop(void) {

do {
	if (Ganador == 0) {
	if (jugadorActual == 1U) { //LOOP JUGADOR 1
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
				Juego_RunLoop();
			}
			else if ( Keypad_GetKey() == 2) {
				soltar_ficha();
				Juego_CambiarJugador();
				Juego_RunLoop();
			};

	}while (Keypad_GetKey() != 2);
}
	else { //JUGADOR 2
		prueba = 1;
				uint32_t tiempoTurno = HAL_GetTick();
				Set_LED(FILA1[0], colorJugador2.R, colorJugador2.G, colorJugador2.B);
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

					} while ( HAL_GetTick() - tiempoTurno >= 4000 && HAL_GetTick() - tiempoTurno < 8000 && Keypad_GetKey() != 2);

					if ( HAL_GetTick() - tiempoTurno >= 8000 ) {
						prueba = 5;
						uint32_t now7 = HAL_GetTick();
						do {} while (HAL_GetTick() - now7 < 100);
						int Columna = i;
						soltar_ficha();
						Juego_CambiarJugador();
						Juego_RunLoop();
					}
					else if ( Keypad_GetKey() == 2) {
						soltar_ficha();
						Juego_CambiarJugador();
						Juego_RunLoop();
					};

			}while (Keypad_GetKey() != 2 && Ganador == 0);
	}
	};
 } while (Ganador == 0);
}


void soltar_ficha(void)
{
 Columna = i;
	for ( Fila = 0; Fila < 8; Fila++) {
		if (jugadorActual == 1U){
			if (MatrizJuego[Fila][Columna] == 0) {
				uint32_t now11 = HAL_GetTick();
				do {} while (HAL_GetTick() - now11 < 100);
				Set_LED(MatrizLeds[Fila-1][Columna], 0, 0, 0);
				Set_LED(MatrizLeds[Fila][Columna], colorJugador1.R, colorJugador1.G, colorJugador1.B);
				WS2812_Send();
				Musica_SonidoFicha();

				MatrizJuego[Fila][Columna] = 1;
				MatrizJuego[Fila-1][Columna] = 0;
			};
		}
		else {
			if (MatrizJuego[Fila][Columna] == 0) {
				uint32_t now10 = HAL_GetTick();
				do {} while (HAL_GetTick() - now10 < 100);
				Set_LED(MatrizLeds[Fila-1][Columna], 0, 0, 0);
				Set_LED(MatrizLeds[Fila][Columna], colorJugador2.R, colorJugador2.G, colorJugador2.B);
				WS2812_Send();
				Musica_SonidoFicha();

				MatrizJuego[Fila][Columna] = 2;
				MatrizJuego[Fila-1][Columna] = 0;
				Fila = Fila;
				};
		};
	};
	detectar_Ganador();

}


void detectar_Ganador(void)
{
	//PLAYER 1

	//Reviso las FILAS
	if ( MatrizJuego[Fila-1][0] == 1 && MatrizJuego[Fila-1][1] ==  1 && MatrizJuego[Fila-1][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[Fila-1][1] == 1 && MatrizJuego[Fila-1][2] ==  1 && MatrizJuego[Fila-1][3] == 1 ){ Ganador = 1; }

	//Reviso las COLUMNAS
	else if ( MatrizJuego[0][Columna] == 1 && MatrizJuego[1][Columna] ==  1 && MatrizJuego[2][Columna] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[1][Columna] == 1 && MatrizJuego[2][Columna] ==  1 && MatrizJuego[3][Columna] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[2][Columna] == 1 && MatrizJuego[3][Columna] ==  1 && MatrizJuego[4][Columna] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[3][Columna] == 1 && MatrizJuego[4][Columna] ==  1 && MatrizJuego[5][Columna] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[4][Columna] == 1 && MatrizJuego[5][Columna] ==  1 && MatrizJuego[6][Columna] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[5][Columna] == 1 && MatrizJuego[6][Columna] ==  1 && MatrizJuego[7][Columna] == 1 ){ Ganador = 1; }

	//Reviso las DIAGONALES con pendiente POSITIVA

	else if ( MatrizJuego[7][0] == 1 && MatrizJuego[6][1] ==  1 && MatrizJuego[5][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[7][1] == 1 && MatrizJuego[6][2] ==  1 && MatrizJuego[5][3] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[6][0] == 1 && MatrizJuego[5][1] ==  1 && MatrizJuego[4][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[6][1] == 1 && MatrizJuego[5][2] ==  1 && MatrizJuego[4][3] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[5][0] == 1 && MatrizJuego[4][1] ==  1 && MatrizJuego[3][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[5][1] == 1 && MatrizJuego[4][2] ==  1 && MatrizJuego[3][3] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[4][0] == 1 && MatrizJuego[3][1] ==  1 && MatrizJuego[2][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[4][1] == 1 && MatrizJuego[3][2] ==  1 && MatrizJuego[2][3] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[3][0] == 1 && MatrizJuego[2][1] ==  1 && MatrizJuego[1][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[3][1] == 1 && MatrizJuego[2][2] ==  1 && MatrizJuego[1][3] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[2][0] == 1 && MatrizJuego[1][1] ==  1 && MatrizJuego[0][2] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[2][1] == 1 && MatrizJuego[1][2] ==  1 && MatrizJuego[0][3] == 1 ){ Ganador = 1; }

	//Reviso las DIAGONALES con pendiente NEGATIVA


	else if ( MatrizJuego[7][3] == 1 && MatrizJuego[6][2] ==  1 && MatrizJuego[5][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[7][2] == 1 && MatrizJuego[6][1] ==  1 && MatrizJuego[5][0] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[6][3] == 1 && MatrizJuego[5][2] ==  1 && MatrizJuego[4][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[6][2] == 1 && MatrizJuego[5][1] ==  1 && MatrizJuego[4][0] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[5][3] == 1 && MatrizJuego[4][2] ==  1 && MatrizJuego[3][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[5][2] == 1 && MatrizJuego[4][1] ==  1 && MatrizJuego[3][0] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[4][3] == 1 && MatrizJuego[3][2] ==  1 && MatrizJuego[2][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[4][2] == 1 && MatrizJuego[3][1] ==  1 && MatrizJuego[2][0] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[3][3] == 1 && MatrizJuego[2][2] ==  1 && MatrizJuego[1][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[3][2] == 1 && MatrizJuego[2][1] ==  1 && MatrizJuego[1][0] == 1 ){ Ganador = 1; }

	else if ( MatrizJuego[2][3] == 1 && MatrizJuego[1][2] ==  1 && MatrizJuego[0][1] == 1 ){ Ganador = 1; }
	else if ( MatrizJuego[2][2] == 1 && MatrizJuego[1][1] ==  1 && MatrizJuego[0][0] == 1 ){ Ganador = 1; }
	//PLAYER 2

	//Reviso las FILAS
	else if ( MatrizJuego[Fila-1][0] == 2 && MatrizJuego[Fila-1][1] ==  2 && MatrizJuego[Fila-1][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[Fila-1][1] == 2 && MatrizJuego[Fila-1][2] ==  2 && MatrizJuego[Fila-1][3] == 2 ){ Ganador = 2; }

	//Reviso las COLUMNAS
	else if ( MatrizJuego[0][Columna] == 2 && MatrizJuego[1][Columna] ==  2 && MatrizJuego[2][Columna] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[1][Columna] == 2 && MatrizJuego[2][Columna] ==  2 && MatrizJuego[3][Columna] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[2][Columna] == 2 && MatrizJuego[3][Columna] ==  2 && MatrizJuego[4][Columna] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[3][Columna] == 2 && MatrizJuego[4][Columna] ==  2 && MatrizJuego[5][Columna] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[4][Columna] == 2 && MatrizJuego[5][Columna] ==  2 && MatrizJuego[6][Columna] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[5][Columna] == 2 && MatrizJuego[6][Columna] ==  2 && MatrizJuego[7][Columna] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[7][0] == 2 && MatrizJuego[6][1] ==  2 && MatrizJuego[5][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[7][1] == 2 && MatrizJuego[6][2] ==  2 && MatrizJuego[5][3] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[6][0] == 2 && MatrizJuego[5][1] ==  2 && MatrizJuego[4][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[6][1] == 2 && MatrizJuego[5][2] ==  2 && MatrizJuego[4][3] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[5][0] == 2 && MatrizJuego[4][1] ==  2 && MatrizJuego[3][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[5][1] == 2 && MatrizJuego[4][2] ==  2 && MatrizJuego[3][3] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[4][0] == 2 && MatrizJuego[3][1] ==  2 && MatrizJuego[2][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[4][1] == 2 && MatrizJuego[3][2] ==  2 && MatrizJuego[2][3] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[3][0] == 2 && MatrizJuego[2][1] ==  2 && MatrizJuego[1][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[3][1] == 2 && MatrizJuego[2][2] ==  2 && MatrizJuego[1][3] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[2][0] == 2 && MatrizJuego[1][1] ==  2 && MatrizJuego[0][2] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[2][1] == 2 && MatrizJuego[1][2] ==  2 && MatrizJuego[0][3] == 2 ){ Ganador = 2; }


	else if ( MatrizJuego[7][3] == 2 && MatrizJuego[6][2] ==  2 && MatrizJuego[5][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[7][2] == 2 && MatrizJuego[6][1] ==  2 && MatrizJuego[5][0] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[6][3] == 2 && MatrizJuego[5][2] ==  2 && MatrizJuego[4][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[6][2] == 2 && MatrizJuego[5][1] ==  2 && MatrizJuego[4][0] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[5][3] == 2 && MatrizJuego[4][2] ==  2 && MatrizJuego[3][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[5][2] == 2 && MatrizJuego[4][1] ==  2 && MatrizJuego[3][0] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[4][3] == 2 && MatrizJuego[3][2] ==  2 && MatrizJuego[2][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[4][2] == 2 && MatrizJuego[3][1] ==  2 && MatrizJuego[2][0] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[3][3] == 2 && MatrizJuego[2][2] ==  2 && MatrizJuego[1][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[3][2] == 2 && MatrizJuego[2][1] ==  2 && MatrizJuego[1][0] == 2 ){ Ganador = 2; }

	else if ( MatrizJuego[2][3] == 2 && MatrizJuego[1][2] ==  2 && MatrizJuego[0][1] == 2 ){ Ganador = 2; }
	else if ( MatrizJuego[2][2] == 2 && MatrizJuego[1][1] ==  2 && MatrizJuego[0][0] == 2 ){ Ganador = 2; };
}
