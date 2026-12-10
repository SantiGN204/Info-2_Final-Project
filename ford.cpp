#include "ford.h"
#include "zonas.h"
#include "items.h"
#include <cmath>

Ford::Ford(int vidaMax)
    : Personaje(QPointF(Cfg::FORD_X_INICIAL, Cfg::PLAT_Y[0] - Cfg::FORD_ALTO),
                QSizeF(Cfg::FORD_ANCHO, Cfg::FORD_ALTO), vidaMax, 0.12),
      vx(Cfg::V_BASE), vy(0.0), posAntY(0.0), enSuelo(true), enLodo(false), petrificado(false),
      plataformaActual(0), ignorar(-1), tBotas(0.0), tHerido(0.0), tInvulnerable(0.0),
      tIngenioso(Cfg::TIEMPO_INGENIOSO), tDeterminado(0.0), tBloqueoItems(0.0), item(nullptr) {}

Ford::~Ford() { delete item; }

void Ford::actualizar(double dt)
{
    if (petrificado) { vx = 0.0; return; }
    posAntY = pos.y();

    if (tIngenioso > 0.0)    tIngenioso -= dt;
    if (tDeterminado > 0.0)  tDeterminado -= dt;
    if (tBloqueoItems > 0.0) tBloqueoItems -= dt;
    if (tBotas > 0.0)        tBotas -= dt;
    if (tHerido > 0.0)       tHerido -= dt;
    if (tInvulnerable > 0.0) tInvulnerable -= dt;

    // F3: a = (F - b v)/m  -> v limite = F/b
    double b = enLodo ? Cfg::B_LODO : Cfg::B_BASE;
    double F = Cfg::FUERZA * (tBotas > 0.0 ? Cfg::MULT_BOTAS : 1.0);
    vx += ((F - b * vx) / Cfg::MASA) * dt;
    pos.setX(pos.x() + vx * dt);

    // F1: y = y0 + v t + 1/2 g t^2 (integrado por pasos)
    if (!enSuelo) {
        vy += Cfg::G * dt;
        pos.setY(pos.y() + vy * dt);
    }
}

bool Ford::saltar()
{
    if (petrificado || !enSuelo) return false;
    vy = -Cfg::V_SALTO;
    enSuelo = false;
    ignorar = -1;
    plataformaActual = -1;
    return true;
}

bool Ford::bajarPlataforma()
{
    if (petrificado || !enSuelo || plataformaActual <= 0) return false;
    ignorar = plataformaActual;
    plataformaActual = -1;
    enSuelo = false;
    vy = 60.0;
    return true;
}

void Ford::resolverPlataformas(const QList<Plataforma*>& plataformas)
{
    if (petrificado || enSuelo) return;
    double h = tam.height();
    double pies = pos.y() + h;
    double piesAnt = posAntY + h;
    if (ignorar >= 0 && pies > Cfg::PLAT_Y[ignorar] + 8.0) ignorar = -1;
    if (vy < 0.0) return;                      // subiendo: las plataformas se atraviesan
    for (int i = 0; i < plataformas.size(); ++i) {
        int idx = plataformas.at(i)->getIndice();
        if (idx == ignorar) continue;
        double s = plataformas.at(i)->getY();
        if (piesAnt <= s + 1.0 && pies >= s) {
            pos.setY(s - h);
            vy = 0.0;
            enSuelo = true;
            plataformaActual = idx;
            break;
        }
    }
}

void Ford::frenarPorObstaculo() { vx *= Cfg::FACTOR_OBSTACULO; }

bool Ford::golpear()
{
    if (petrificado || tInvulnerable > 0.0) return false;
    tInvulnerable = 1.5;
    tHerido = 0.4;
    if (recibirDanio(1)) petrificar();
    return true;
}

void Ford::petrificar()
{
    petrificado = true;
    vx = 0.0;
}

EstadoFord Ford::getEstado() const
{
    if (petrificado) return EstadoFord::Petrificado;
    if (tHerido > 0.0) return EstadoFord::Herido;
    if (!enSuelo) return vy < 0.0 ? EstadoFord::Saltar : EstadoFord::Bajando;
    return EstadoFord::Correr;
}

int Ford::estadoAnim() const { return static_cast<int>(getEstado()); }

bool Ford::visible() const
{
    if (tInvulnerable > 0.0 && !petrificado) return std::fmod(tInvulnerable, 0.2) > 0.1;
    return true;
}

void Ford::recogerItem(ItemUsable* it)
{
    delete item;
    item = it;
}

bool Ford::puedeUsarItem() const
{
    return item != nullptr && tIngenioso <= 0.0 && tBloqueoItems <= 0.0 && !petrificado;
}

bool Ford::usarItem(Nivel& nivel)
{
    if (!puedeUsarItem()) return false;
    item->usar(*this, nivel);
    delete item;
    item = nullptr;
    tIngenioso = Cfg::TIEMPO_INGENIOSO;
    return true;
}

QString Ford::nombreItem() const { return item ? item->nombre() : QString(); }

void Ford::activarDeterminado()
{
    tDeterminado = Cfg::REC_DETERMINADO;
    tBloqueoItems = Cfg::BLOQUEO_ITEMS;
    vx += Cfg::IMPULSO_FORD;
}
