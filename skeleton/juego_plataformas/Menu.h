#pragma once
#include "Pantalla.h"

class Intro : public Pantalla {
public:
    void init(PxPhysics* p, PxScene* s) override;
};

class MenuNiveles : public Pantalla {
public:
    explicit MenuNiveles(int desbloqueados) : _desbloqueados(desbloqueados) {}
    void init(PxPhysics* p, PxScene* s) override;
private:
    int _desbloqueados;
};
