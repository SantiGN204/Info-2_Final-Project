#ifndef NIVEL_H
#define NIVEL_H

#include <QList>
#include <random>
#include "constantes.h"

class ObjetoJuego;
class Ford;
class Plataforma;
class ZonaLodosa;
class Obstaculo;
class ItemUsable;
class OjoVolador;
class MiniMonstruo;
class Proyectil;

enum class EstadoNivel { Jugando, Ganado, Perdido };

// Una sola clase para ambos niveles: idNivel (1 o 2) e idDificultad (1 facil, 2 dificil)
// deciden el comportamiento con condicionales. Capa logica: solo Qt Core.
class Nivel
{
public:
    Nivel(int idNivel, int idDificultad);      // lanza std::invalid_argument / std::logic_error
    ~Nivel();

    void actualizar(double dt);                // paso de la logica (dt en segundos)

    // entradas del jugador
    bool saltar();
    bool bajarPlataforma();
    bool disparar();                           // solo nivel 1 dificil
    bool usarItem();                           // tecla Q

    // efectos externos (items)
    void alejarOjos(double px);

    // consultas para la interfaz
    QList<ObjetoJuego*> todosLosObjetos() const;
    const QList<OjoVolador*>& getOjos() const { return ojos; }
    Ford* getFord() const { return ford; }
    EstadoNivel getEstado() const { return estado; }
    int getIdNivel() const { return idNivel; }
    int getIdDificultad() const { return idDificultad; }
    double getTiempo() const { return tiempo; }
    double getDuracion() const { return duracion; }
    double getProgresoArma() const { return tiempo / duracion; }
    double getDistanciaOjos() const { return distOjos; }
    double getDeterminadoVisual() const { return tDetVisual; }
    double camaraX() const;

private:
    // construccion y reglas del nivel 1
    void construirNivel1();
    void actualizarOjos(double dt);
    void generar(double dt);
    void generarObstaculo();
    void generarLodo();
    void generarItem();
    void generarMini();
    bool puntoLibre(int plataforma, double x, double margen) const;
    void colisiones();
    void limpiar();
    void ganar();
    void perder();
    double xSpawn() const;
    double azar(double a, double b);
    int entero(int a, int b);

    int idNivel, idDificultad;
    EstadoNivel estado;
    double tiempo, duracion;

    Ford* ford;
    QList<Plataforma*> plataformas;
    QList<ZonaLodosa*> lodos;
    QList<Obstaculo*> obstaculos;
    QList<ItemUsable*> items;
    QList<OjoVolador*> ojos;
    QList<MiniMonstruo*> minis;
    QList<Proyectil*> proyectiles;

    double distOjos, impulsoDet, tDetVisual;
    double tObs, tLodo, tItem, tMini;
    std::mt19937 gen;
};

#endif
