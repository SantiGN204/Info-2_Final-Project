#include "minimonstruo.h"
#include "constantes.h"

MiniMonstruo::MiniMonstruo(double x, int p)
    : Personaje(QPointF(x, Cfg::PLAT_Y[p] - Cfg::MINI_ALTO), QSizeF(Cfg::MINI_ANCHO, Cfg::MINI_ALTO), 1, 0.1),
      vel(-Cfg::MINI_VEL) {}

void MiniMonstruo::actualizar(double dt) { pos.setX(pos.x() + vel * dt); }
