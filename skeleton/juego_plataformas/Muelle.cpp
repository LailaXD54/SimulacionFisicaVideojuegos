#include "Muelle.h"

void Muelle::construir() {
    _figuras.clear();
    float alto = techo() - (_pos.y - _mit.y);
    for (int i = 0; i < 4; ++i)
        figura(PxBoxGeometry(_mit.x, alto / 12, _mit.z),
               PxVec3(_pos.x, _pos.y - _mit.y + alto * (i + 0.5f) / 4, _pos.z),
               Vector4(0.2f, 0.8f, 0.3f, 1));
}

void Muelle::tocar(Jugador& j) {
    _cuboEncima = false;
    if (!alineado(j)) {
        if (_comprimido) { _comprimido = false; construir(); }
        return;
    }
    // Comprimido y pasa a esfera: salto alto
    if (_comprimido && !j.cubo && j.pos.y - Jugador::R <= techo() + 0.3f) {
        j.vy = _potencia * 1.5f;
        _comprimido = false;
        construir();
    }
    else if (aterriza(j, techo())) {
        if (j.cubo) { j.apoyar(techo()); _cuboEncima = true; }
        else j.vy = _potencia;
    }
}

void Muelle::tecla(unsigned char k, Jugador& j) {
    if ((k == 'e' || k == 'E') && j.cubo && _cuboEncima) { _comprimido = true; construir(); }
}
