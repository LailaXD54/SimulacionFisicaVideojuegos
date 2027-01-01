#include "Plataforma.h"

void Plataforma::construir() {
    _figuras.clear();
    if (_rota) return;
    Vector4 color = _fragil ? Vector4(0.8f, 0.6f, 0.4f, 1) : Vector4(0.5f, 0.3f, 0.1f, 1);
    figura(PxBoxGeometry(_mit), _pos, color);
}

void Plataforma::tocar(Jugador& j) {
    float techo = _pos.y + _mit.y;
    if (_rota || !aterriza(j, techo)) return;
    if (_fragil && j.cubo && j.vy < -3) { _rota = true; construir(); }
    else j.apoyar(techo);
}
