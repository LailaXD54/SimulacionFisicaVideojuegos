#pragma once
#include "Objeto.h"

// Zona que empuja sin chocar. Cuanto más largo es vel, más rápido
class VectorVelocidad : public Objeto {
public:
    VectorVelocidad(PxVec3 pos, PxVec3 mit, PxVec3 vel) : Objeto(pos, mit), _vel(vel) { construir(); }
    void tocar(Jugador& j) override { if (toca(j)) j.impulsar(_vel); }
    void setVelocidad(PxVec3 v) { _vel = v; construir(); }
private:
    void construir() override;
    PxVec3 _vel;
};
