#include "proyectiles.h"

Proyectil::Proyectil(QPointF p, QSizeF t, QPointF v, int d, double margen)
    : ObjetoJuego(p, t, margen), vel(v), danio(d) {}

void Proyectil::actualizar(double dt) { pos += vel * dt; }
