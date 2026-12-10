#ifndef FORD_H
#define FORD_H

#include "personaje.h"
#include "constantes.h"
#include <QList>
#include <QString>

class Plataforma;
class ItemUsable;
class Nivel;

enum class EstadoFord { Correr = 0, Saltar = 1, Bajando = 2, Herido = 3, Petrificado = 4 };

class Ford : public Personaje
{
public:
    explicit Ford(int vidaMax);
    ~Ford() override;

    void actualizar(double dt) override;
    TipoObjeto tipo() const override { return TipoObjeto::Ford; }
    int estadoAnim() const override;
    bool visible() const override;

    // movimiento
    bool saltar();                                   // F1
    bool bajarPlataforma();
    void resolverPlataformas(const QList<Plataforma*>& plataformas);
    void setEnLodo(bool v) { enLodo = v; }           // F3 (cambia b)
    void frenarPorObstaculo();
    double getVx() const { return vx; }

    // dano
    bool golpear();                                  // mini monstruo (dificil)
    void petrificar();
    bool estaPetrificado() const { return petrificado; }
    EstadoFord getEstado() const;

    // rasgo Ingenioso (items con Q)
    void recogerItem(ItemUsable* it);                // reemplaza el guardado
    bool puedeUsarItem() const;
    bool usarItem(Nivel& nivel);
    QString nombreItem() const;
    double getTIngenioso() const { return tIngenioso; }
    double getTBloqueoItems() const { return tBloqueoItems; }
    void activarBotas(double segundos) { tBotas = segundos; }

    // rasgo Determinado (automatico)
    bool determinadoDisponible() const { return tDeterminado <= 0.0 && !petrificado; }
    void activarDeterminado();
    double getTDeterminado() const { return tDeterminado; }

private:
    double vx, vy;
    double posAntY;
    bool enSuelo, enLodo, petrificado;
    int plataformaActual, ignorar;
    double tBotas, tHerido, tInvulnerable;
    double tIngenioso, tDeterminado, tBloqueoItems;
    ItemUsable* item;       // dinamico, propiedad de Ford
};

#endif
