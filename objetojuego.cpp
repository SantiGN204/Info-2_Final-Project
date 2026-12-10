#include "objetojuego.h"

ObjetoJuego::ObjetoJuego(QPointF posicion, QSizeF tamano, double m)
    : pos(posicion), tam(tamano), margen(m), activo(true) {}

QRectF ObjetoJuego::hitbox() const
{
    double mx = tam.width() * margen;
    double my = tam.height() * margen;
    return QRectF(pos.x() + mx, pos.y() + my, tam.width() - 2 * mx, tam.height() - 2 * my);
}
