#include "zonas.h"
#include "items.h"
#include <cmath>

Zona::Zona(QPointF esquina, double ancho, double alto, double margen)
    : ObjetoJuego(esquina, QSizeF(ancho, alto), margen) {}

static double altoPlataforma(int i) { return i == 0 ? Cfg::ALTO - Cfg::PLAT_Y[0] : 36.0; }

Plataforma::Plataforma(int i)
    : Zona(QPointF(0, Cfg::PLAT_Y[i]), Cfg::ANCHO + 256.0, altoPlataforma(i)), indice(i) {}

void Plataforma::seguirCamara(double camX)
{
    pos.setX(std::floor(camX / 128.0) * 128.0);
}

ZonaLodosa::ZonaLodosa(double x, double ancho, int p)
    : Zona(QPointF(x, Cfg::PLAT_Y[p] - 12.0), ancho, 14.0), plataforma(p) {}

double Obstaculo::ancho(TipoObs t)
{
    switch (t) { case TipoObs::Roca: return 56; case TipoObs::Tronco: return 90;
                 case TipoObs::Estacas: return 64; default: return 56; }
}
double Obstaculo::alto(TipoObs t)
{
    switch (t) { case TipoObs::Roca: return 56; case TipoObs::Tronco: return 40;
                 case TipoObs::Estacas: return 50; default: return 56; }
}

Obstaculo::Obstaculo(double x, TipoObs tipoObs, int p)
    : Zona(QPointF(x, Cfg::PLAT_Y[p] - alto(tipoObs)), ancho(tipoObs), alto(tipoObs), 0.1),
      t(tipoObs), plataforma(p), resistencia(2), golpeado(false), contenido(nullptr) {}

Obstaculo::~Obstaculo() { delete contenido; }

bool Obstaculo::recibirDisparo()
{
    if (!esRompible()) return false;
    resistencia--;
    return resistencia <= 0;
}

ItemUsable* Obstaculo::soltarContenido()
{
    ItemUsable* it = contenido;
    contenido = nullptr;
    return it;
}
