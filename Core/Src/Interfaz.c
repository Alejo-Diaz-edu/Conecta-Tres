#include "interfaz.h"
#include "stm32f4xx_hal.h"
#include "pantalla.h"
#include "keypad.h"
#include "juego.h"

#include "colores.h"
/* Debe coincidir con MAX_LED definido en pantalla.c */
#define MAX_LED 32
volatile int Entra = 0;
volatile int MENUSELECT = 0;
int G = 0;
int H = 0;
/* Funciones definidas en pantalla.c */

//uint32_t ultimoCambio = HAL_GetTick();
void SecuenciaInicio(void)
{
	/* Colores (R, G, B) con los que se recorre la matriz al arrancar */
	const uint8_t colores[][3] = {
		{15, 0, 0},   // Rojo
		{0, 15, 0},   // Verde
		{0, 0, 15},   // Azul
		{0, 0, 0}   // Cierre

	};
	const uint8_t numColores = sizeof(colores) / sizeof(colores[0]);


	for (uint8_t c = 0; c < numColores; c++)
	{
		for (int i = 0; i < MAX_LED; i++)
		{
			Set_LED(i, colores[c][0], colores[c][1], colores[c][2]);
			WS2812_Send();
			HAL_Delay(20);
		}
	}

	/* Apaga todos los LEDs al terminar la animación */
	for (int i = 0; i < MAX_LED; i++)
	{
		Set_LED(i, 0, 0, 0);
	}
	WS2812_Send();



	for (int i = 0; i < MAX_LED; i++)
		{
			Set_LED(i, 0, 0, 0);
		}
		WS2812_Send();


}

void Menu(void)
{
	Musica_SonidoMenu();
	do{
		Entra = 20;
   switch (Keypad_GetKey()){
	   					case 10:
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
	    				}
	for (int i = 0; i < MAX_LED; i++)
			{
				Set_LED(i, 5, 5, 5);
			}
	Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);

	Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
	Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);

	Set_LED(31, 0, 15, 20);
	Set_LED(27, 0, 15, 20);
	Set_LED(23, 0, 15, 20);

	Set_LED(30, 20, 20, 20);
	Set_LED(26, 20, 20, 0);
	Set_LED(22, 20, 20, 20);

	Set_LED(29, 0, 15, 20);
	Set_LED(25, 0, 15, 20);
	Set_LED(21, 0, 15, 20);



	Set_LED(12, 20, 0, 0);
	Set_LED(8, 20, 0, 0);
	Set_LED(13, 20, 0, 0);
	Set_LED(9, 20, 0, 0);

	Set_LED(4, 0, 20, 0);
	Set_LED(0, 0, 20, 0);
	Set_LED(5, 0, 20, 0);
	Set_LED(1, 0, 20, 0);

			WS2812_Send();

	} while (Keypad_GetKey() != 11);
	Musica_SonidoMenu();

	Entra == 10;
// ARRANCA CONDICIONES POR BOTONES

do {

	if ( Keypad_GetKey() == 1 ){
		do{
			Entra = 1;
			Musica_SonidoMenu();

		for (int i = 0; i < MAX_LED; i++)
					{
			Set_LED(i, 5, 5, 5);
					}
		Set_LED(31, 0, 15, 20);
		Set_LED(27, 0, 15, 20);
		Set_LED(23, 0, 15, 20);

		Set_LED(30, 20, 20, 20);
		Set_LED(26, 20, 20, 0);
		Set_LED(22, 20, 20, 20);

		Set_LED(29, 0, 15, 20);
		Set_LED(25, 0, 15, 20);
		Set_LED(21, 0, 15, 20);

			Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);
			Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);

			Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
			Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);

			Set_LED(12, 20, 0, 0);
			Set_LED(8, 20, 0, 0);
			Set_LED(13, 20, 0, 0);
			Set_LED(9, 20, 0, 0);

			Set_LED(4, 0, 20, 0);
			Set_LED(0, 0, 20, 0);
			Set_LED(5, 0, 20, 0);
			Set_LED(1, 0, 20, 0);

			WS2812_Send();

			uint32_t now = HAL_GetTick();
			do {} while (HAL_GetTick() - now < 300);
			//HAL_Delay(500);

		for (int i = 0; i < MAX_LED; i++)
							{
					Set_LED(i, 5, 5, 5);
							}
		Set_LED(31, 0, 15, 20);
		Set_LED(27, 0, 15, 20);
		Set_LED(23, 0, 15, 20);

		Set_LED(30, 20, 20, 20);
		Set_LED(26, 20, 20, 0);
		Set_LED(22, 20, 20, 20);

		Set_LED(29, 0, 15, 20);
		Set_LED(25, 0, 15, 20);
		Set_LED(21, 0, 15, 20);

			Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);
			Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);

			Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
			Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);
			Set_LED(4, 0, 20, 0);
			Set_LED(0, 0, 20, 0);
			Set_LED(5, 0, 20, 0);
			Set_LED(1, 0, 20, 0);
			WS2812_Send();

		uint32_t now2 = HAL_GetTick();
		do {} while (HAL_GetTick() - now2 < 300);
			//HAL_Delay(500);

		} while (Keypad_GetKey() == 1);
		if (Keypad_GetKey() == 3 ){
			Menu();
		}
		else if (Keypad_GetKey() == 2) {
			MENUSELECT = 1;
			for (int i = 0; i < MAX_LED; i++)
								{
						Set_LED(i, 0, 0, 0);
								}
			WS2812_Send();

		}
	}




	else if ( Keypad_GetKey() == 3 ){
		do{
			Musica_SonidoMenu();

			Entra = 2;

		for (int i = 0; i < MAX_LED; i++)
			{
			Set_LED(i, 5, 5, 5);
			}

		Set_LED(31, 0, 15, 20);
		Set_LED(27, 0, 15, 20);
		Set_LED(23, 0, 15, 20);

		Set_LED(30, 20, 20, 20);
		Set_LED(26, 20, 20, 0);
		Set_LED(22, 20, 20, 20);

		Set_LED(29, 0, 15, 20);
		Set_LED(25, 0, 15, 20);
		Set_LED(21, 0, 15, 20);

		Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);
		Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);

		Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);

			Set_LED(12, 20, 0, 0);
			Set_LED(8, 20, 0, 0);
			Set_LED(13, 20, 0, 0);
			Set_LED(9, 20, 0, 0);

			Set_LED(4, 0, 20, 0);
			Set_LED(0, 0, 20, 0);
			Set_LED(5, 0, 20, 0);
			Set_LED(1, 0, 20, 0);

			WS2812_Send();

			uint32_t now3 = HAL_GetTick();
			do {} while (HAL_GetTick() - now3< 300);
			//HAL_Delay(500);

		for (int i = 0; i < MAX_LED; i++)
			{
			Set_LED(i, 5, 5, 5);
			}

		Set_LED(31, 0, 15, 20);
		Set_LED(27, 0, 15, 20);
		Set_LED(23, 0, 15, 20);

		Set_LED(30, 20, 20, 20);
		Set_LED(26, 20, 20, 0);
		Set_LED(22, 20, 20, 20);

		Set_LED(29, 0, 15, 20);
		Set_LED(25, 0, 15, 20);
		Set_LED(21, 0, 15, 20);

		Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);
		Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);

		Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);
			Set_LED(12, 20, 0, 0);
			Set_LED(8, 20, 0, 0);
			Set_LED(13, 20, 0, 0);
			Set_LED(9, 20, 0, 0);

			WS2812_Send();

		uint32_t now4 = HAL_GetTick();
		do {} while (HAL_GetTick() - now4 < 300);
			//HAL_Delay(500);

		} while ( Keypad_GetKey() == 3);
		if (Keypad_GetKey() == 1 ){
			Menu();
		}
		else if (Keypad_GetKey() == 2) {
			MENUSELECT = 2;
						for (int i = 0; i < MAX_LED; i++){
								Set_LED(i, 0, 0, 0);
						}
			WS2812_Send();

		}
	}
} while ( Keypad_GetKey() != 2 );
Musica_SonidoInicio();
}
void MenuAnimacion(void)
{
	Set_LED(0, 20, 20, 20);
	Set_LED(31, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(1, 20, 20, 20);
	Set_LED(30, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(2, 20, 20, 20);
	Set_LED(29, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(3, 20, 20, 20);
	Set_LED(28, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(16, 20, 20, 20);
	Set_LED(15, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(17, 20, 20, 20);
	Set_LED(14, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(18, 20, 20, 20);
	Set_LED(13, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(19, 20, 20, 20);
	Set_LED(12, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();


	Set_LED(23, 20, 20, 20);
	Set_LED(8, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(22, 20, 20, 20);
	Set_LED(9, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(21, 20, 20, 20);
	Set_LED(10, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(20, 20, 20, 20);
	Set_LED(11, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(7, 20, 20, 20);
	Set_LED(24, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(6, 20, 20, 20);
	Set_LED(25, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(5, 20, 20, 20);
	Set_LED(26, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(4, 20, 20, 20);
	Set_LED(27, 20, 20, 20);
	HAL_Delay(100);
	WS2812_Send();

	HAL_Delay(20);
}

void GanadorAnimacion(void)
{
	for (int i = 0; i < MAX_LED; i++)
			{
			Set_LED(i, 10, 10, 10);
			}
	WS2812_Send();
	HAL_Delay(100);

	if (Ganador == 1){
	Set_LED(19, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(3, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(23, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(7, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(27, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(11, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(31, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(15, colorJugador1.R, colorJugador1.G, colorJugador1.B);

	HAL_Delay(100);
	WS2812_Send();

	Set_LED(30, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(26, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(14, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(10, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(29, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(25, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(13, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(9, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(28, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(24, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(12, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(8, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();

	Set_LED(20, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(4, colorJugador1.R, colorJugador1.G, colorJugador1.B);

	HAL_Delay(100);
	WS2812_Send();

	Set_LED(16, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(0, colorJugador1.R, colorJugador1.G, colorJugador1.B);

	HAL_Delay(100);
	WS2812_Send();

	Set_LED(17, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	Set_LED(1, colorJugador1.R, colorJugador1.G, colorJugador1.B);
	HAL_Delay(100);
	WS2812_Send();
	}
	else{
		Set_LED(19, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(3, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(23, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(7, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(27, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(11, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(31, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(15, colorJugador2.R, colorJugador2.G, colorJugador2.B);

		HAL_Delay(100);
		WS2812_Send();

		Set_LED(30, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(26, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(14, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(10, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(29, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(25, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(13, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(9, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(28, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(24, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(12, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(8, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();

		Set_LED(20, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(4, colorJugador2.R, colorJugador2.G, colorJugador2.B);

		HAL_Delay(100);
		WS2812_Send();

		Set_LED(16, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(0, colorJugador2.R, colorJugador2.G, colorJugador2.B);

		HAL_Delay(100);
		WS2812_Send();

		Set_LED(17, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		Set_LED(1, colorJugador2.R, colorJugador2.G, colorJugador2.B);
		HAL_Delay(100);
		WS2812_Send();
	};
}
