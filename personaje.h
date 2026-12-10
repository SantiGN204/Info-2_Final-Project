#ifndef PERSONAJE_H
#define PERSONAJE_H

#include "objetojuego.h"

// Padre de Ford, Bill, OjoVolador y MiniMonstruo: seres con vida.
class Personaje : public ObjetoJuego
{
public:
    Personaje(QPointF p, QSizeF t, int vidaMax, double margen = 0.1);
    int getVida() const { return vida; }
    int getVidaMax() const { return vidaMax; }
    bool estaVivo() const { return vida > 0; }
    virtual bool recibirDanio(int d);   // true si muere
protected:
    int vida;
    int vidaMax;
};

#endif
