#ifndef MUSICA_H_
#define MUSICA_H_

#include "stm32f4xx_hal.h"

/* ------------------------------------------------------------------ */
/*  Notas musicales (frecuencia en Hz)                                  */
/*  Las octavas 6 y 7 caen cerca de la resonancia del buzzer (~2 kHz),  */
/*  por lo que suenan con mayor volumen que el resto.                   */
/* ------------------------------------------------------------------ */
#define NOTA_SILENCIO 0

#define NOTA_DO4   262
#define NOTA_RE4   294
#define NOTA_MI4   330
#define NOTA_FA4   349
#define NOTA_SOL4  392
#define NOTA_LA4   440
#define NOTA_SI4   494

#define NOTA_DO5   523
#define NOTA_RE5   587
#define NOTA_MI5   659
#define NOTA_FA5   698
#define NOTA_SOL5  784
#define NOTA_LA5   880
#define NOTA_SI5   988

#define NOTA_DO6   1047   // cerca de la resonancia
#define NOTA_RE6   1175
#define NOTA_MI6   1319
#define NOTA_FA6   1397
#define NOTA_SOL6  1568
#define NOTA_LA6   1760
#define NOTA_SI6   1976

#define NOTA_DO7   2093   // pico de volumen esperado
#define NOTA_RE7   2349
#define NOTA_MI7   2637

typedef struct {
    uint32_t frecuencia;     // Hz (0 = silencio)
    uint32_t duracion_ms;
} Nota_t;

/* API básica, equivalente a Set_LED / WS2812_Send pero para sonido */
void Musica_Init(void);
void Musica_Tono(uint32_t frecuencia, uint32_t duracion_ms);
void Musica_Silencio(uint32_t duracion_ms);
void Musica_Detener(void);
void Musica_ReproducirMelodia(const Nota_t *melodia, uint16_t cantidadNotas);

/* Efectos de sonido listos para enganchar a eventos del juego */
void Musica_SonidoMovimiento(void);
void Musica_SonidoFicha(void);
void Musica_SonidoGanador(uint8_t jugador);
void Musica_SonidoMenu(void);
void Musica_SonidoInicio(void);

#endif /* MUSICA_H_ */
