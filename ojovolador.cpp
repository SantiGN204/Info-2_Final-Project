#include "ojovolador.h"
#include <cmath>

OjoVolador::OjoVolador(int p, double periodoRayo, double faseRayo, double f)
    : Personaje(QPointF(0, 0), QSizeF(Cfg::OJO_ANCHO, Cfg::OJO_ALTO), 1, 0.1),
      plataforma(p), yCentro(Cfg::PLAT_Y[p] - 50.0), fase(f), t(0.0),
      tRayo(periodoRayo * 0.8 + faseRayo) {}

void OjoVolador::actualizar(double dt)
{
    t += dt;
    tRayo -= dt;
    double y = yCentro + Cfg::OJO_AMPLITUD * std::sin(Cfg::OJO_OMEGA * t + fase);
    pos.setY(y - tam.height() / 2.0);
}
