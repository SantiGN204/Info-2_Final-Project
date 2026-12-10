#include "personaje.h"

Personaje::Personaje(QPointF p, QSizeF t, int vMax, double margen)
    : ObjetoJuego(p, t, margen), vida(vMax), vidaMax(vMax) {}

bool Personaje::recibirDanio(int d)
{
    vida -= d;
    if (vida < 0) vida = 0;
    return vida == 0;
}
