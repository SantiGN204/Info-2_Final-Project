#ifndef JUEGO_H
#define JUEGO_H

#include <QStringList>

class Nivel;

// Clase gestora. Al iniciar el programa NO existe ningun nivel: se crea al terminar la
// cinematica y se destruye al terminar el nivel.
class Juego
{
public:
    enum class Estado { Menu, Dificultad, Cinematica, EnNivel, Derrota, Final };

    Juego();
    ~Juego();

    Nivel* crearNivel(int idNivel, int idDificultad);   // puede lanzar excepciones
    void destruirNivel();
    Nivel* getNivel() const { return nivel; }

    void setDificultad(int d) { dificultad = d; }
    int getDificultad() const { return dificultad; }
    void setNivelActual(int n) { nivelActual = n; }
    int getNivelActual() const { return nivelActual; }
    Estado getEstado() const { return estado; }
    void setEstado(Estado e) { estado = e; }
    QStringList getDialogos(int nivel) const;

private:
    Estado estado;
    Nivel* nivel;
    int dificultad, nivelActual;
    QStringList dialogosN1, dialogosN2;
};

#endif
