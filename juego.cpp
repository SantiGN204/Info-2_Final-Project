#include "juego.h"
#include "nivel.h"

Juego::Juego() : estado(Estado::Menu), nivel(nullptr), dificultad(1), nivelActual(1)
{
    dialogosN1 << "FORD: Las lecturas de energia no tienen sentido. Algo esta alterando el volcan."
               << "BILL: Seis dedos! Que casualidad encontrarte aqui. Tengo grandes planes para este lugar."
               << "FORD: Bill, debi imaginarlo. No voy a permitir que interfieras con esta dimension."
               << "BILL: Quiero ver como lo intentas. Te enviare unos amigos para que juegues un rato. Diviertete!"
               << "FORD: Mi arma necesita dos minutos para cargarse. Tengo que mantenerme en movimiento.";
    dialogosN2 << "FORD: Por fin me deshice de esos ojos. Ahora debo cerrar el acceso de Bill."
               << "BILL: De verdad crees que puedes detenerme con tus juguetes?"
               << "FORD: Si logro debilitarlo, tendre una oportunidad para lanzar el dispositivo de bloqueo. No puedo desperdiciarla.";
}

Juego::~Juego() { destruirNivel(); }

Nivel* Juego::crearNivel(int idNivel, int idDificultad)
{
    destruirNivel();
    nivel = new Nivel(idNivel, idDificultad);   // si lanza, nivel queda en nullptr
    return nivel;
}

void Juego::destruirNivel()
{
    delete nivel;
    nivel = nullptr;
}

QStringList Juego::getDialogos(int n) const { return n == 1 ? dialogosN1 : dialogosN2; }
