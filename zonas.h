#ifndef ZONAS_H
#define ZONAS_H

#include "objetojuego.h"
#include "constantes.h"
class ItemUsable;

// Areas estaticas del escenario con las que Ford interactua por contacto.
class Zona : public ObjetoJuego
{
public:
    Zona(QPointF esquina, double ancho, double alto, double margen = 0.0);
    void actualizar(double) override {}
    double getIzquierda() const { return pos.x(); }
    double getDerecha() const { return pos.x() + tam.width(); }
    double getArriba() const { return pos.y(); }
    double getAbajo() const { return pos.y() + tam.height(); }
    bool contiene(const ObjetoJuego& o) const { return rect().intersects(o.hitbox()); }
};

class Plataforma : public Zona
{
public:
    explicit Plataforma(int indice);
    TipoObjeto tipo() const override { return TipoObjeto::Plataforma; }
    int getIndice() const { return indice; }
    double getY() const { return Cfg::PLAT_Y[indice]; }
    void seguirCamara(double camX);   // la franja visual se desplaza con la camara
private:
    int indice;
};

class ZonaLodosa : public Zona
{
public:
    ZonaLodosa(double x, double ancho, int plataforma);
    TipoObjeto tipo() const override { return TipoObjeto::ZonaLodosa; }
    double getCoeficiente() const { return Cfg::B_LODO; }
    int getPlataforma() const { return plataforma; }
private:
    int plataforma;
};

enum class TipoObs { Roca = 0, Tronco = 1, Estacas = 2, Caja = 3 };

class Obstaculo : public Zona
{
public:
    Obstaculo(double x, TipoObs t, int plataforma);
    ~Obstaculo() override;
    TipoObjeto tipo() const override { return TipoObjeto::Obstaculo; }
    int subtipo() const override { return static_cast<int>(t); }
    bool esRompible() const { return t == TipoObs::Caja; }
    bool recibirDisparo();                    // true si se rompio
    void setContenido(ItemUsable* it) { contenido = it; }
    ItemUsable* soltarContenido();            // entrega la propiedad del item
    bool fueGolpeado() const { return golpeado; }
    void marcarGolpeado() { golpeado = true; }
    int getPlataforma() const { return plataforma; }
private:
    static double ancho(TipoObs t);
    static double alto(TipoObs t);
    TipoObs t;
    int plataforma;
    int resistencia;
    bool golpeado;
    ItemUsable* contenido;
};

#endif
