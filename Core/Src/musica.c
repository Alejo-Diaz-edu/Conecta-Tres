#include "musica.h"


extern TIM_HandleTypeDef htim3;          /* <-- Timer del buzzer (ajustar) */
#define TIM_BUZZER          (&htim3)
#define CANAL_BUZZER        TIM_CHANNEL_1
#define TICK_TIMER_BUZZER   1000000UL    /* 1 MHz -> Prescaler = 71 */

static void Musica_SetFrecuencia(uint32_t frecuencia)
{
	if (frecuencia == 0)
	{
		__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, 0);
		return;
	}

	uint32_t arr = (TICK_TIMER_BUZZER / frecuencia) - 1;

	__HAL_TIM_SET_AUTORELOAD(TIM_BUZZER, arr);
	__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, (arr + 1) / 2); /* 50% duty */
	__HAL_TIM_SET_COUNTER(TIM_BUZZER, 0);
}

void Musica_Init(void)
{
	__HAL_TIM_SET_PRESCALER(TIM_BUZZER, 71); /* tick de 1 us con SYSCLK=72MHz */
	HAL_TIM_PWM_Start(TIM_BUZZER, CANAL_BUZZER);
	__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, 0); /* arranca en silencio */
}

void Musica_Tono(uint32_t frecuencia, uint32_t duracion_ms)
{
	Musica_SetFrecuencia(frecuencia);

	uint32_t inicio = HAL_GetTick();
	do {} while (HAL_GetTick() - inicio < duracion_ms);

	__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, 0); /* corta el tono */
}

void Musica_Silencio(uint32_t duracion_ms)
{
	__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, 0);
	uint32_t inicio = HAL_GetTick();
	do {} while (HAL_GetTick() - inicio < duracion_ms);
}

void Musica_Detener(void)
{
	__HAL_TIM_SET_COMPARE(TIM_BUZZER, CANAL_BUZZER, 0);
}

void Musica_ReproducirMelodia(const Nota_t *melodia, uint16_t cantidadNotas)
{
	for (uint16_t n = 0; n < cantidadNotas; n++)
	{
		if (melodia[n].frecuencia == NOTA_SILENCIO)
			Musica_Silencio(melodia[n].duracion_ms);
		else
			Musica_Tono(melodia[n].frecuencia, melodia[n].duracion_ms);
	}
}

/* ===================================================================== *
 *  EFECTOS DE SONIDO DEL JUEGO
 *  (mismo espiritu que las animaciones de Interfaz.c: tablas simples
 *   que se recorren con Musica_ReproducirMelodia)
 * ===================================================================== */

void Musica_SonidoMovimiento(void)
{
	/* Beep MUY corto al mover el cursor entre columnas.
	 * Lo dejo en 12 ms para no frenar la respuesta del teclado,
	 * ya que Musica_Tono es bloqueante (igual que el resto del proyecto). */
	Musica_Tono(NOTA_DO7, 20);
}

void Musica_SonidoFicha(void)
{
	static const Nota_t melodia[] = {
			{ NOTA_LA6, 60 },
			{ NOTA_DO7, 80 },
	};
	Musica_ReproducirMelodia(melodia, sizeof(melodia) / sizeof(melodia[0]));
}

void Musica_SonidoGanador(uint8_t jugador)
{
	/* Fanfarria ROJA (Jugador 1): caracter marcial -> redobles en una
	 * misma nota, escala ascendente, arpegios y remate sostenido.
	 * Duracion total aprox: 4.4 s. Original, no reproduce ninguna obra
	 * existente. */
	static const Nota_t fanfarriaJ1[] = {
			{ NOTA_DO6,  100 }, { NOTA_DO6,  100 }, { NOTA_DO6,  100 }, { NOTA_SOL6, 250 },
			{ NOTA_SILENCIO, 50 },
			{ NOTA_DO7,  100 }, { NOTA_DO7,  100 }, { NOTA_DO7,  100 }, { NOTA_SOL6, 250 },
			{ NOTA_SILENCIO, 100 },
			{ NOTA_MI6, 120 }, { NOTA_FA6, 120 }, { NOTA_SOL6, 120 },
			{ NOTA_LA6, 120 }, { NOTA_SI6, 120 }, { NOTA_DO7, 120 },
			{ NOTA_SILENCIO, 80 },
			{ NOTA_SOL6, 150 }, { NOTA_DO7, 150 }, { NOTA_MI7, 150 },
			{ NOTA_SILENCIO, 60 },
			{ NOTA_SOL6, 150 }, { NOTA_DO7, 150 }, { NOTA_MI7, 150 },
			{ NOTA_SILENCIO, 100 },
			{ NOTA_DO7, 200 }, { NOTA_SI6, 200 }, { NOTA_DO7, 200 },
			{ NOTA_SILENCIO, 60 },
			{ NOTA_DO7, 600 },
	};

	/* Fanfarria AZUL (Jugador 2): caracter saltarin/sincopado -> alterna
	 * registros agudo/grave, escala mas rapida y un motivo repetido
	 * "picado" antes del remate. Duracion total aprox: 3.9 s. Tambien
	 * original, distinta en ritmo y contorno melodico a la de J1. */
	static const Nota_t fanfarriaJ2[] = {
			{ NOTA_SOL5, 90 }, { NOTA_SOL6, 90 }, { NOTA_SOL5, 90 }, { NOTA_SOL6, 90 },
			{ NOTA_LA5,  90 }, { NOTA_LA6,  90 }, { NOTA_LA5,  90 }, { NOTA_LA6,  90 },
			{ NOTA_SILENCIO, 60 },
			{ NOTA_SI5, 100 }, { NOTA_DO6, 100 }, { NOTA_RE6, 100 }, { NOTA_MI6, 100 },
			{ NOTA_FA6, 100 }, { NOTA_SOL6, 100 }, { NOTA_LA6, 100 }, { NOTA_SI6, 100 },
			{ NOTA_SILENCIO, 80 },
			{ NOTA_DO7, 80 }, { NOTA_SILENCIO, 40 }, { NOTA_DO7, 80 }, { NOTA_SILENCIO, 40 },
			{ NOTA_MI7, 160 },
			{ NOTA_SILENCIO, 60 },
			{ NOTA_DO7, 80 }, { NOTA_SILENCIO, 40 }, { NOTA_DO7, 80 }, { NOTA_SILENCIO, 40 },
			{ NOTA_SOL6, 200 },
			{ NOTA_SILENCIO, 100 },
			{ NOTA_LA6, 150 }, { NOTA_DO7, 150 }, { NOTA_MI7, 150 },
			{ NOTA_SILENCIO, 60 },
			{ NOTA_DO7, 700 },
	};

	if (jugador == 1U)
		Musica_ReproducirMelodia(fanfarriaJ1, sizeof(fanfarriaJ1) / sizeof(fanfarriaJ1[0]));
	else
		Musica_ReproducirMelodia(fanfarriaJ2, sizeof(fanfarriaJ2) / sizeof(fanfarriaJ2[0]));
}

void Musica_SonidoMenu(void)
{
	Musica_Tono(NOTA_SOL5, 40);
}

void Musica_SonidoInicio(void)
{
	static const Nota_t inicio[] = {
			{ NOTA_DO5,  100 },
			{ NOTA_MI5,  100 },
			{ NOTA_SOL5, 100 },
			{ NOTA_DO6,  200 },
	};
	Musica_ReproducirMelodia(inicio, sizeof(inicio) / sizeof(inicio[0]));
}
