#ifndef CONSTANTES_H
#define CONSTANTES_H

// Todos los parametros ajustables del juego (valores iniciales del informe).
// Unidades: pixeles, segundos. En pantalla el eje Y crece hacia abajo.
namespace Cfg {

constexpr double ANCHO = 1280.0;
constexpr double ALTO  = 720.0;
constexpr double PASO  = 1.0 / 60.0;          // paso fijo de la logica

// Plataformas del nivel 1 (0 = baja, 1 = media, 2 = alta): y de la superficie
constexpr int    NUM_PLAT = 3;
constexpr double PLAT_Y[3] = {560.0, 420.0, 280.0};

// Ford
constexpr double FORD_ANCHO = 56.0;
constexpr double FORD_ALTO  = 90.0;
constexpr double FORD_X_INICIAL  = 520.0;
constexpr double FORD_X_PANTALLA = 520.0;     // x fija de Ford en la camara
constexpr int    VIDAS_DIFICIL = 5;

// F1 movimiento parabolico (salto)
constexpr double G       = 900.0;
constexpr double V_SALTO = 560.0;             // altura maxima = v^2/(2g) = 174 px

// F3 friccion: a = (F - b*v)/m
constexpr double MASA    = 1.0;
constexpr double FUERZA  = 1200.0;
constexpr double B_BASE  = 4.0;               // v limite = 300 px/s
constexpr double B_LODO  = 8.0;               // v limite = 150 px/s
constexpr double V_BASE  = FUERZA / B_BASE;
constexpr double MULT_BOTAS = 1.35;           // v limite = 405 px/s
constexpr double BOTAS_DURACION = 5.0;
constexpr double FACTOR_OBSTACULO = 0.4;      // vx *= 0.4 al chocar

// Rasgos de Ford
constexpr double TIEMPO_INGENIOSO = 20.0;
constexpr double REC_DETERMINADO  = 40.0;
constexpr double BLOQUEO_ITEMS    = 10.0;
constexpr double DIST_DETERMINADO = 100.0;    // se activa con un ojo a menos de esto
constexpr double DIST_TRAS_DETERM = 300.0;    // distancia que queda tras el impulso
constexpr double IMPULSO_FORD     = 600.0;    // velocidad extra visual de Ford
constexpr double VEL_IMPULSO_DIST = 500.0;    // px/s a los que se aleja el ojo

// Nivel 1
constexpr double DURACION_N1     = 120.0;
constexpr double DIST_INICIAL    = 400.0;
constexpr double DIST_MAX        = 420.0;     // los botas/cristal no superan esto
constexpr double ACERCAMIENTO    = 8.0;       // px/s que se acercan los ojos
constexpr double K_REL           = 0.3;       // efecto de la velocidad de Ford en la distancia
constexpr double CRISTAL_RETROCESO = 150.0;
constexpr double AVISO_RAYO      = 1.0;
constexpr double PERIODO_RAYO_FACIL   = 5.0;
constexpr double PERIODO_RAYO_DIFICIL = 4.0;

// F2 oscilatorio (ojos): y = yCentro + A*sen(w*t + fase)
constexpr double OJO_AMPLITUD = 12.0;
constexpr double OJO_OMEGA    = 3.0;
constexpr double OJO_ANCHO = 80.0, OJO_ALTO = 60.0;

constexpr double MINI_ANCHO = 48.0, MINI_ALTO = 48.0;
constexpr double MINI_VEL   = 90.0;           // se mueve hacia la izquierda (mundo)
constexpr double DISPARO_VEL = 950.0;
constexpr double RAYO_VEL    = 700.0;
constexpr double ITEM_TAM    = 40.0;
}

#endif
