#ifndef PROYECTILES_H
#define PROYECTILES_H

#include "objetojuego.h"
#include "constantes.h"

class Proyectil : public ObjetoJuego
{
public:
    Proyectil(QPointF p, QSizeF t, QPointF velocidad, int danio, double margen = 0.1);
    void actualizar(double dt) override;
    int getDanio() const { return danio; }
protected:
    QPointF vel;
    int danio;
};

// Rectilineo horizontal (solo dificil, nivel 1)
class DisparoFord : public Proyectil
{
public:
    explicit DisparoFord(QPointF p)
        : Proyectil(p, QSizeF(28, 10), QPointF(Cfg::DISPARO_VEL, 0), 1, 0.0) {}
    TipoObjeto tipo() const override { return TipoObjeto::DisparoFord; }
};

// Rayo petrificador de los ojos (horizontal, aviso de 1 s antes de salir)
class RayoOjo : public Proyectil
{
public:
    explicit RayoOjo(QPointF p)
        : Proyectil(p, QSizeF(140, 14), QPointF(Cfg::RAYO_VEL, 0), 1, 0.0) {}
    TipoObjeto tipo() const override { return TipoObjeto::RayoOjo; }
};

#endif
