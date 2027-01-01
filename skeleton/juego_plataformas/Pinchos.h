#pragma once
#include "Objeto.h"

class Pinchos : public Objeto {
public:
    Pinchos(PxVec3 pos, PxVec3 mit) : Objeto(pos, mit) { construir(); }
    void tocar(Jugador& j) override { if (toca(j)) j.muerto = true; }
private:
    void construir() override;
};
