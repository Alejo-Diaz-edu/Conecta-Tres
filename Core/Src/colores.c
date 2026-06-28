#include "juego.h"
#include "keypad.h"
#include "pantalla.h"
#include "colores.h"
#include "stm32f4xx_hal.h"
/* Valores iniciales: Jugador 1 = Rojo, Jugador 2 = Azul */
Color_t colorJugador1 = {20, 0, 0};
Color_t colorJugador2 = {0, 0, 20};

/* ------------------------------------------------------------------ */
/*  Paleta de colores para elegir. Agregar/quitar colores acá es      */
/*  suficiente, el indice se ajusta solo con el modulo (%).           */
/* ------------------------------------------------------------------ */
static const Color_t paletaColores[] = {
		{20,  0,  0},   // Rojo
		{0,   0, 20},   // Azul
		{0,  20,  0},   // Verde
		{20, 20,  0},   // Amarillo
		{20,  0, 20},   // Magenta
		{0,  20, 20},   // Cian
		{20, 10,  0},   // Naranja
		{20, 20, 20},   // Blanco
};
#define CANTIDAD_COLORES (sizeof(paletaColores) / sizeof(paletaColores[0]))

/* indiceColorJ1 arranca en 0 (Rojo) e indiceColorJ2 en 1 (Azul),     */
/* para que coincida con los valores iniciales de arriba.            */
static uint8_t indiceColorJ1 = 0;
static uint8_t indiceColorJ2 = 1;

void Colores_SiguienteJugador1(void)
{
	indiceColorJ1 = (indiceColorJ1 + 1) % CANTIDAD_COLORES;
	colorJugador1 = paletaColores[indiceColorJ1];
}

void Colores_SiguienteJugador2(void)
{
	indiceColorJ2 = (indiceColorJ2 + 1) % CANTIDAD_COLORES;
	colorJugador2 = paletaColores[indiceColorJ2];
}
