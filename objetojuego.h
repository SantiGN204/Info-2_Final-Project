#ifndef OBJETOJUEGO_H
#define OBJETOJUEGO_H

#include <QPointF>
#include <QSizeF>
#include <QRectF>

enum class TipoObjeto { Ford = 0, Ojo, Mini, DisparoFord, RayoOjo, Obstaculo,
                        ZonaLodosa, Plataforma, ItemCristal, ItemBotas };

// Clase abstracta base de todo lo que existe en el escenario (Qt Core: QPointF, QSizeF, QRectF).
class ObjetoJuego
{
public:
    ObjetoJuego(QPointF posicion, QSizeF tamano, double margen = 0.1);
    virtual ~ObjetoJuego() = default;

    virtual void actualizar(double dt) = 0;
    virtual TipoObjeto tipo() const = 0;
    virtual int subtipo() const { return 0; }
    virtual int estadoAnim() const { return 0; }   // para elegir la animacion
    virtual bool visible() const { return true; }

    QPointF getPos() const { return pos; }
    void setPos(QPointF p) { pos = p; }
    QSizeF getTam() const { return tam; }
    QRectF rect() const { return QRectF(pos, tam); }
    QRectF hitbox() const;                         // rect() reducido por 'margen'
    bool estaActivo() const { return activo; }
    void desactivar() { activo = false; }

protected:
    QPointF pos;       // esquina superior izquierda (coordenadas del mundo)
    QSizeF  tam;
    double  margen;    // fraccion por lado que se recorta para la hitbox
    bool    activo;
};

#endif
