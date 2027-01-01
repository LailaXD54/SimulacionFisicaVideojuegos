#pragma once
#include "Objeto.h"

class Bandera : public Objeto {
public:
    explicit Bandera(PxVec3 pos) : Objeto(pos, PxVec3(0.4f, 2, 0.4f)) { construir(); }
    void tocar(Jugador& j) override { if (toca(j)) alcanzada = true; }
    bool alcanzada = false;
    bool completado() const override { return alcanzada; }
private:
    void construir() override;
};
