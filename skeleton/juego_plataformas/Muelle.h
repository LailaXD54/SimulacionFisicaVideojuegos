#pragma once
#include "Objeto.h"

class Muelle : public Objeto {
public:
    Muelle(PxVec3 pos, PxVec3 mit, float potencia = 16) : Objeto(pos, mit), _potencia(potencia) { construir(); }
    void tocar(Jugador& j) override;
    void tecla(unsigned char k, Jugador& j) override;
    void reiniciar() override { _comprimido = _cuboEncima = false; construir(); }
private:
    void construir() override;
    float techo() const { return _pos.y + (_comprimido ? 0 : _mit.y); }
    float _potencia;
    bool _comprimido = false, _cuboEncima = false;
};
