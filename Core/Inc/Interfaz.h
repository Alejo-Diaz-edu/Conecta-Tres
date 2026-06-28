#ifndef INTERFAZ_H
#define INTERFAZ_H
extern volatile int MENUSELECT;
/**
 * @brief  Animación de bienvenida: recorre todos los LEDs de la matriz
 *         con distintos colores. Se ejecuta una sola vez al arrancar.
 */
void SecuenciaInicio(void);
void MenuAnimacion(void);
/**
 * @brief  Punto de entrada del menú principal del juego.
 *         La lógica interna (navegación con el teclado, opciones, etc.)
 *         se completa por fuera de este esqueleto.
 */
void Menu(void);

#endif /* INTERFAZ_H */
