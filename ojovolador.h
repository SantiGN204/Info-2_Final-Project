#ifndef OJOVOLADOR_H
#define OJOVOLADOR_H

#include "personaje.h"
#include "constantes.h"

class OjoVolador : public Personaje
{
public:
    OjoVolador(int plataforma, double periodoRayo, double faseRayo, double fase);
    void actualizar(double dt) override;           // F2: oscilatorio
    TipoObjeto tipo() const override { return TipoObjeto::Ojo; }
    int estadoAnim() const override { return cargando() ? 1 : 0; }

    void setX(double x) { pos.setX(x); }
    bool cargando() const { return tRayo > 0.0 && tRayo <= Cfg::AVISO_RAYO; }
    bool listoParaDisparar() const { return tRayo <= 0.0; }
    void reiniciarRayo(double periodo) { tRayo = periodo; }
    double getYRayo() const { return Cfg::PLAT_Y[plataforma] - 40.0; }
    int getPlataforma() const { return plataforma; }
private:
    int plataforma;
    double yCentro, fase, t, tRayo;
};

#endif
