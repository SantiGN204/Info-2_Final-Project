#ifndef MINIMONSTRUO_H
#define MINIMONSTRUO_H

#include "personaje.h"

// Enemigo debil frontal (dificil). Un disparo lo destruye.
class MiniMonstruo : public Personaje
{
public:
    MiniMonstruo(double x, int plataforma);
    void actualizar(double dt) override;
    TipoObjeto tipo() const override { return TipoObjeto::Mini; }
private:
    double vel;
};

#endif
