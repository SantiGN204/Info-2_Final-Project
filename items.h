#ifndef ITEMS_H
#define ITEMS_H

#include "objetojuego.h"
#include <QString>

class Ford;
class Nivel;

// Padre de los items. El efecto se aplica con usar() cuando Ford presiona Q.
class ItemUsable : public ObjetoJuego
{
public:
    explicit ItemUsable(QPointF p, double tiempoVida = -1.0);
    void actualizar(double dt) override;
    virtual void usar(Ford& ford, Nivel& nivel) = 0;
    virtual QString nombre() const = 0;
    bool expirado() const { return tVida == 0.0; }
protected:
    double tVida;        // < 0 : no desaparece
};

class ItemCristal : public ItemUsable
{
public:
    explicit ItemCristal(QPointF p, double tiempoVida = -1.0) : ItemUsable(p, tiempoVida) {}
    TipoObjeto tipo() const override { return TipoObjeto::ItemCristal; }
    void usar(Ford& ford, Nivel& nivel) override;      // aleja a los ojos 150 px
    QString nombre() const override { return "Cristal"; }
};

class ItemBotas : public ItemUsable
{
public:
    explicit ItemBotas(QPointF p, double tiempoVida = -1.0) : ItemUsable(p, tiempoVida) {}
    TipoObjeto tipo() const override { return TipoObjeto::ItemBotas; }
    void usar(Ford& ford, Nivel& nivel) override;      // fuerza x1.35 durante 5 s
    QString nombre() const override { return "Botas"; }
};

#endif
