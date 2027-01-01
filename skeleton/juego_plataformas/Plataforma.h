#pragma once
#include "Objeto.h"

class Plataforma : public Objeto {
public:
    Plataforma(PxVec3 pos, PxVec3 mit, bool fragil = false) : Objeto(pos, mit), _fragil(fragil) { construir(); }
    void tocar(Jugador& j) override;
    void reiniciar() override { _rota = false; construir(); }
private:
    void construir() override;
    bool _fragil, _rota = false;
};
