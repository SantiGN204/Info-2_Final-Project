#include "nivel.h"
#include "ford.h"
#include "zonas.h"
#include "items.h"
#include "ojovolador.h"
#include "minimonstruo.h"
#include "proyectiles.h"
#include <QtAlgorithms>
#include <stdexcept>
#include <cmath>

Nivel::Nivel(int id, int dif)
    : idNivel(id), idDificultad(dif), estado(EstadoNivel::Jugando), tiempo(0.0), duracion(Cfg::DURACION_N1),
      ford(nullptr), distOjos(Cfg::DIST_INICIAL), impulsoDet(0.0), tDetVisual(0.0),
      tObs(2.0), tLodo(6.0), tItem(6.0), tMini(5.0), gen(std::random_device{}())
{
    // Validar antes de reservar memoria dinamica (si lanza, no hay fugas)
    if (id != 1 && id != 2) throw std::invalid_argument("idNivel debe ser 1 o 2");
    if (dif != 1 && dif != 2) throw std::invalid_argument("idDificultad debe ser 1 (facil) o 2 (dificil)");
    if (id == 2) throw std::logic_error("El nivel 2 aun no esta implementado");
    construirNivel1();
}

Nivel::~Nivel()
{
    delete ford;
    qDeleteAll(plataformas);
    qDeleteAll(lodos);
    qDeleteAll(obstaculos);
    qDeleteAll(items);
    qDeleteAll(ojos);
    qDeleteAll(minis);
    qDeleteAll(proyectiles);
}

void Nivel::construirNivel1()
{
    ford = new Ford(idDificultad == 2 ? Cfg::VIDAS_DIFICIL : 1);
    for (int i = 0; i < Cfg::NUM_PLAT; ++i) {
        plataformas.append(new Plataforma(i));
        double periodo = (idDificultad == 1) ? Cfg::PERIODO_RAYO_FACIL : Cfg::PERIODO_RAYO_DIFICIL;
        ojos.append(new OjoVolador(i, periodo, i * 1.3, i * 2.1));
    }
}

double Nivel::camaraX() const { return ford->getPos().x() - Cfg::FORD_X_PANTALLA; }
double Nivel::xSpawn() const { return camaraX() + Cfg::ANCHO + 150.0; }
double Nivel::azar(double a, double b) { return std::uniform_real_distribution<double>(a, b)(gen); }
int Nivel::entero(int a, int b) { return std::uniform_int_distribution<int>(a, b)(gen); }

bool Nivel::saltar() { return estado == EstadoNivel::Jugando && ford->saltar(); }
bool Nivel::bajarPlataforma() { return estado == EstadoNivel::Jugando && ford->bajarPlataforma(); }
bool Nivel::usarItem() { return estado == EstadoNivel::Jugando && ford->usarItem(*this); }

void Nivel::alejarOjos(double px)
{
    distOjos += px;
    if (distOjos > Cfg::DIST_MAX) distOjos = Cfg::DIST_MAX;
}

bool Nivel::disparar()
{
    if (estado != EstadoNivel::Jugando || idNivel != 1 || idDificultad != 2) return false;
    QPointF p(ford->getPos().x() + Cfg::FORD_ANCHO, ford->getPos().y() + Cfg::FORD_ALTO * 0.4);
    proyectiles.append(new DisparoFord(p));
    return true;
}

void Nivel::actualizar(double dt)
{
    if (estado != EstadoNivel::Jugando) return;
    tiempo += dt;
    if (tDetVisual > 0.0) tDetVisual -= dt;
    if (tiempo >= duracion) { ganar(); return; }

    // lodo segun la posicion del paso anterior
    bool enLodo = false;
    for (int i = 0; i < lodos.size(); ++i)
        if (lodos.at(i)->contiene(*ford)) { enLodo = true; break; }
    ford->setEnLodo(enLodo);

    ford->actualizar(dt);
    ford->resolverPlataformas(plataformas);
    for (int i = 0; i < plataformas.size(); ++i) plataformas.at(i)->seguirCamara(camaraX());

    actualizarOjos(dt);
    generar(dt);

    for (int i = 0; i < minis.size(); ++i) minis.at(i)->actualizar(dt);
    for (int i = 0; i < proyectiles.size(); ++i) proyectiles.at(i)->actualizar(dt);

    colisiones();
    limpiar();
    if (ford->estaPetrificado()) perder();
}

void Nivel::actualizarOjos(double dt)
{
    // Distancia ford-ojos: se cierra con el tiempo; la velocidad de Ford la altera (F3)
    double vRel = ford->getVx() - Cfg::V_BASE;
    distOjos += (Cfg::K_REL * vRel - Cfg::ACERCAMIENTO) * dt;
    if (impulsoDet > 0.0) { distOjos += Cfg::VEL_IMPULSO_DIST * dt; impulsoDet -= dt; }
    if (distOjos > Cfg::DIST_MAX) distOjos = Cfg::DIST_MAX;

    // Determinado: se activa solo cuando un ojo esta muy cerca
    if (distOjos < Cfg::DIST_DETERMINADO && ford->determinadoDisponible()) {
        ford->activarDeterminado();
        impulsoDet = (Cfg::DIST_TRAS_DETERM - distOjos) / Cfg::VEL_IMPULSO_DIST;
        tDetVisual = 0.8;
    }

    double periodo = (idDificultad == 1) ? Cfg::PERIODO_RAYO_FACIL : Cfg::PERIODO_RAYO_DIFICIL;
    for (int i = 0; i < ojos.size(); ++i) {
        OjoVolador* o = ojos.at(i);
        // todos los ojos alineados en x
        o->setX(ford->getPos().x() - distOjos - o->getTam().width());
        o->actualizar(dt);
        if (o->listoParaDisparar()) {
            QPointF p(o->getPos().x() + o->getTam().width(), o->getYRayo());
            proyectiles.append(new RayoOjo(p));
            o->reiniciarRayo(periodo);
        }
    }
}

void Nivel::generar(double dt)
{
    tObs -= dt;  if (tObs <= 0.0)  { generarObstaculo(); tObs = azar(1.3, 2.3); }
    tLodo -= dt; if (tLodo <= 0.0) { generarLodo();      tLodo = azar(7.0, 11.0); }
    tItem -= dt; if (tItem <= 0.0) { generarItem();      tItem = azar(13.0, 17.0); }
    if (idDificultad == 2) {
        tMini -= dt;
        if (tMini <= 0.0) { generarMini(); tMini = azar(3.5, 5.5); }
    }
}

bool Nivel::puntoLibre(int p, double x, double margen) const
{
    for (int i = 0; i < obstaculos.size(); ++i)
        if (obstaculos.at(i)->getPlataforma() == p && std::fabs(obstaculos.at(i)->getPos().x() - x) < margen)
            return false;
    for (int i = 0; i < lodos.size(); ++i)
        if (lodos.at(i)->getPlataforma() == p && x < lodos.at(i)->getDerecha() + 80.0 && x + 120.0 > lodos.at(i)->getIzquierda() - 80.0)
            return false;
    int bloqueadas = 0;                       // nunca bloquear las 3 plataformas a la vez
    for (int q = 0; q < Cfg::NUM_PLAT; ++q) {
        if (q == p) continue;
        bool b = false;
        for (int i = 0; i < obstaculos.size(); ++i)
            if (obstaculos.at(i)->getPlataforma() == q && std::fabs(obstaculos.at(i)->getPos().x() - x) < 320.0)
                b = true;
        if (b) bloqueadas++;
    }
    return bloqueadas < 2;
}

void Nivel::generarObstaculo()
{
    int p = entero(0, 2);
    double x = xSpawn();
    if (!puntoLibre(p, x, 260.0)) return;
    obstaculos.append(new Obstaculo(x, static_cast<TipoObs>(entero(0, 2)), p));
}

void Nivel::generarLodo()
{
    int p = entero(0, 2);
    double x = xSpawn();
    if (!puntoLibre(p, x + 130.0, 300.0)) return;
    lodos.append(new ZonaLodosa(x, 260.0, p));
}

void Nivel::generarItem()
{
    int p = entero(0, 2);
    double x = xSpawn();
    ItemUsable* it;
    if (azar(0.0, 1.0) < 0.55) it = new ItemCristal(QPointF(x, Cfg::PLAT_Y[p] - 70.0));
    else                        it = new ItemBotas(QPointF(x, Cfg::PLAT_Y[p] - 70.0));

    if (idDificultad == 1) {                  // facil: el item esta libre
        items.append(it);
    } else {                                  // dificil: dentro de una caja que hay que romper
        if (!puntoLibre(p, x, 260.0)) { delete it; tItem = 1.0; return; }
        Obstaculo* caja = new Obstaculo(x, TipoObs::Caja, p);
        caja->setContenido(it);
        obstaculos.append(caja);
    }
}

void Nivel::generarMini()
{
    minis.append(new MiniMonstruo(xSpawn(), entero(0, 2)));
}

void Nivel::colisiones()
{
    const QRectF fb = ford->hitbox();

    for (int i = 0; i < ojos.size(); ++i)
        if (ojos.at(i)->hitbox().intersects(fb)) ford->petrificar();

    for (int i = 0; i < proyectiles.size(); ++i) {
        Proyectil* p = proyectiles.at(i);
        if (!p->estaActivo()) continue;
        if (p->tipo() == TipoObjeto::RayoOjo) {
            if (p->hitbox().intersects(fb)) { ford->petrificar(); p->desactivar(); }
            continue;
        }
        bool usado = false;                    // DisparoFord
        for (int j = 0; j < minis.size() && !usado; ++j) {
            if (minis.at(j)->estaActivo() && p->hitbox().intersects(minis.at(j)->hitbox())) {
                minis.at(j)->desactivar();
                p->desactivar();
                usado = true;
            }
        }
        for (int j = 0; j < obstaculos.size() && !usado; ++j) {
            Obstaculo* o = obstaculos.at(j);
            if (!o->estaActivo() || !p->hitbox().intersects(o->hitbox())) continue;
            if (o->recibirDisparo()) {
                ItemUsable* c = o->soltarContenido();
                if (c) { c->setPos(QPointF(o->getPos().x(), o->getPos().y() - 20.0)); items.append(c); }
                o->desactivar();
            }
            p->desactivar();
            usado = true;
        }
    }

    for (int i = 0; i < obstaculos.size(); ++i) {
        Obstaculo* o = obstaculos.at(i);
        if (o->estaActivo() && !o->fueGolpeado() && o->hitbox().intersects(fb)) {
            ford->frenarPorObstaculo();
            o->marcarGolpeado();
        }
    }

    for (int i = items.size() - 1; i >= 0; --i)
        if (items.at(i)->estaActivo() && items.at(i)->hitbox().intersects(fb))
            ford->recogerItem(items.takeAt(i));

    for (int i = 0; i < minis.size(); ++i) {
        MiniMonstruo* m = minis.at(i);
        if (m->estaActivo() && m->hitbox().intersects(fb)) {
            ford->golpear();
            m->desactivar();
        }
    }
}

template <class T>
static void purgar(QList<T*>& lista, double izq, double der)
{
    for (int i = lista.size() - 1; i >= 0; --i) {
        T* o = lista.at(i);
        double x = o->getPos().x();
        if (!o->estaActivo() || x + o->getTam().width() < izq || x > der) {
            delete o;
            lista.removeAt(i);
        }
    }
}

void Nivel::limpiar()
{
    double izq = camaraX() - 400.0;
    double der = camaraX() + Cfg::ANCHO + 600.0;
    purgar(obstaculos, izq, der);
    purgar(lodos, izq, der);
    purgar(items, izq, der);
    purgar(minis, izq, der);
    purgar(proyectiles, izq, der);
}

void Nivel::ganar()
{
    estado = EstadoNivel::Ganado;      // el arma cargada destruye a los ojos
    for (int i = 0; i < ojos.size(); ++i) ojos.at(i)->desactivar();
    qDeleteAll(proyectiles);
    proyectiles.clear();
}

void Nivel::perder() { estado = EstadoNivel::Perdido; }

QList<ObjetoJuego*> Nivel::todosLosObjetos() const
{
    QList<ObjetoJuego*> r;
    for (int i = 0; i < plataformas.size(); ++i) r.append(plataformas.at(i));
    for (int i = 0; i < lodos.size(); ++i) r.append(lodos.at(i));
    for (int i = 0; i < obstaculos.size(); ++i) if (obstaculos.at(i)->estaActivo()) r.append(obstaculos.at(i));
    for (int i = 0; i < items.size(); ++i) if (items.at(i)->estaActivo()) r.append(items.at(i));
    for (int i = 0; i < ojos.size(); ++i) if (ojos.at(i)->estaActivo()) r.append(ojos.at(i));
    for (int i = 0; i < minis.size(); ++i) if (minis.at(i)->estaActivo()) r.append(minis.at(i));
    for (int i = 0; i < proyectiles.size(); ++i) if (proyectiles.at(i)->estaActivo()) r.append(proyectiles.at(i));
    r.append(ford);
    return r;
}
