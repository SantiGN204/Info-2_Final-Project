#include "items.h"
#include "ford.h"
#include "nivel.h"
#include "constantes.h"

ItemUsable::ItemUsable(QPointF p, double tiempoVida)
    : ObjetoJuego(p, QSizeF(Cfg::ITEM_TAM, Cfg::ITEM_TAM), 0.1), tVida(tiempoVida) {}

void ItemUsable::actualizar(double dt)
{
    if (tVida > 0.0) {
        tVida -= dt;
        if (tVida <= 0.0) { tVida = 0.0; desactivar(); }
    }
}

void ItemCristal::usar(Ford&, Nivel& nivel) { nivel.alejarOjos(Cfg::CRISTAL_RETROCESO); }
void ItemBotas::usar(Ford& ford, Nivel&)    { ford.activarBotas(Cfg::BOTAS_DURACION); }
